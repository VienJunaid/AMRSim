/*
Author:  Vien Tran
Class:   ECE 4122
Last Date Modified: 12/06/2026
Description:
    Robot implementation
*/

// Robot.cpp
#include "sim/Robot.hpp"

#include <algorithm>
#include <cmath>

const char* toString(RobotState s)
{
    switch (s)
    {
    case RobotState::Idle:      return "Idle";
    case RobotState::ToPickup:  return "ToPickup";
    case RobotState::Working:   return "Working";
    case RobotState::ToDropoff: return "ToDropoff";
    }
    return "Unknown";
}

Robot::Robot(int id, Vec2 startPos, float radius, float speed)
    : id_(id), pos_(startPos), radius_(radius), speed_(speed)
{
}

Vec2 Robot::target() const
{
    if (!mission_)
        return pos_;
    if (state_ == RobotState::ToPickup)
        return mission_->pickup;
    if (state_ == RobotState::ToDropoff)
        return mission_->dropoff;
    return pos_;
}

void Robot::assignMission(const Mission& m)
{
    mission_ = m;
    state_ = RobotState::ToPickup;
    workTimer_ = 0.f;
}

RobotIntent Robot::computeIntent(const WorldSnapshot& snap, const SimConfig& cfg) const
{
    RobotIntent intent;
    intent.nextPos = pos_;
    intent.velocity = Vec2();
    intent.workTimer = workTimer_;

    // Parked states: no motion.
    if (state_ == RobotState::Idle)
        return intent;
    if (state_ == RobotState::Working)
    {
        intent.workTimer = workTimer_ - cfg.dt;
        return intent;
    }

    // Driving states: steer toward the target.
    Vec2 toTarget = target() - pos_;
    float dist = toTarget.length();
    float stepLen = speed_ * cfg.dt;

    // Close enough to land on the target this tick -> snap to it.
    if (dist <= stepLen)
    {
        intent.nextPos = target();
        intent.velocity = toTarget * (1.f / cfg.dt);
        return intent;
    }

    Vec2 heading = toTarget.normalized();
    Vec2 desired = heading * speed_;

    // ---- Simulated 2D LIDAR sweep -------------------------------------
    // This is the main per-robot work that we parallelize.
    //
    // (a) Collect neighbors close enough to show up on the sensor.
    //     thread_local: each worker thread reuses its own buffer, so there is
    //     no allocation per robot and no sharing between threads.
    thread_local std::vector<Vec2> nearby;
    nearby.clear();
    float reach = cfg.sensorRange + radius_;
    for (std::size_t j = 0; j < snap.positions.size(); ++j)
    {
        if (static_cast<int>(j) == id_)
            continue;
        Vec2 offset = snap.positions[j] - pos_;
        if (offset.lengthSq() < reach * reach)
            nearby.push_back(offset);
    }

    // (b) Cast every ray against every nearby robot (ray-circle intersection)
    //     and keep the closest hit. Each hit pushes us the opposite way,
    //     harder the closer it is. Rays pointing backwards are ignored:
    //     a robot shouldn't run away from someone following it.
    Vec2 push;
    int hitRays = 0;
    float blockedAhead = 0.f;   // how close the nearest obstacle straight ahead is (0..1)
    float r2 = radius_ * radius_;
    for (const Vec2& dir : snap.rayDirs)
    {
        float facing = dot(dir, heading);   // 1 = straight ahead, -1 = behind
        if (facing < -0.2f)
            continue;

        float closest = cfg.sensorRange;
        for (const Vec2& c : nearby)
        {
            float t = dot(c, dir);              // distance along the ray to the closest approach
            if (t <= 0.f)
                continue;                       // neighbor is behind this ray
            float perp2 = c.lengthSq() - t * t; // squared distance from ray to neighbor center
            if (perp2 > r2)
                continue;                       // ray misses
            float hit = t - std::sqrt(r2 - perp2);
            if (hit < closest)
                closest = std::max(hit, 0.f);
        }
        if (closest < cfg.sensorRange)
        {
            float strength = (cfg.sensorRange - closest) / cfg.sensorRange;   // 0..1
            push -= dir * strength;
            ++hitRays;
            if (facing > 0.7f)   // within ~45 deg of our heading
                blockedAhead = std::max(blockedAhead, strength);
        }
    }
    Vec2 avoid = hitRays > 0 ? push * (1.f / hitRays) : Vec2();


    Vec2 right(-heading.y, heading.x);
    avoid += right * blockedAhead;

    float fade = std::clamp(dist / cfg.sensorRange, 0.25f, 1.f);
    avoid = avoid * fade;

    Vec2 vel = desired + avoid * (speed_ * cfg.avoidWeight);
    // Never exceed max speed.
    if (vel.length() > speed_)
        vel = vel.normalized() * speed_;

    intent.velocity = vel;
    intent.nextPos = pos_ + vel * cfg.dt;
    return intent;
}

RobotEvent Robot::applyIntent(const RobotIntent& intent, const SimConfig& cfg)
{
    pos_ = intent.nextPos;
    vel_ = intent.velocity;

    switch (state_)
    {
    case RobotState::Idle:
        return RobotEvent::None;

    case RobotState::ToPickup:
        if (distance(pos_, mission_->pickup) <= cfg.arriveTolerance)
        {
            state_ = RobotState::Working;
            workTimer_ = cfg.workDuration;
            vel_ = Vec2();
            return RobotEvent::ArrivedAtPickup;
        }
        return RobotEvent::None;

    case RobotState::Working:
        workTimer_ = intent.workTimer;
        if (workTimer_ <= 0.f)
        {
            workTimer_ = 0.f;
            state_ = RobotState::ToDropoff;
            mission_->status = MissionStatus::PickedUp;
            return RobotEvent::FinishedWork;
        }
        return RobotEvent::None;

    case RobotState::ToDropoff:
        if (distance(pos_, mission_->dropoff) <= cfg.arriveTolerance)
        {
            state_ = RobotState::Idle;
            vel_ = Vec2();
            mission_.reset();
            return RobotEvent::ArrivedAtDropoff;
        }
        return RobotEvent::None;
    }
    return RobotEvent::None;
}