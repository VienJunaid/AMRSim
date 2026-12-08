/*
Author:  Vien Tran
Class:   ECE 4122
Last Date Modified: 12/06/2026
Description:
    Declares the Robot class (state machine, mission, and motion)
*/

// Robot.hpp
// One AMR: its state machine, current mission, and motion.
//
// Threading contract:
//   computeIntent() is CONST and only reads this robot + the snapshot,
//   so worker threads can call it on different robots at the same time.
//   applyIntent() mutates the robot and is only called from the main thread.
#pragma once

#include "core/Config.hpp"
#include "core/Vec2.hpp"
#include "sim/Mission.hpp"

#include <optional>
#include <vector>

enum class RobotState
{
    Idle,       // no mission, waiting for the dispatcher
    ToPickup,   // driving to mission.pickup
    Working,    // parked at pickup, workTimer counting down ("WORKING" label)
    ToDropoff   // driving to mission.dropoff
};

const char* toString(RobotState s);

// What happened during applyIntent(), so World can tell the dispatcher.
enum class RobotEvent
{
    None,
    ArrivedAtPickup,
    FinishedWork,
    ArrivedAtDropoff
};

// Read only data shared by every robot during the parallel phase.
struct WorldSnapshot
{
    std::vector<Vec2> positions;   // positions[i] belongs to robot with id i
    std::vector<Vec2> rayDirs;     // unit direction of each LIDAR ray (precomputed once)
};

// Output of the parallel phase: where this robot WANTS to be next tick.
struct RobotIntent
{
    Vec2 nextPos;
    Vec2 velocity;
    float workTimer = 0.f;
};

class Robot
{
public:
    Robot(int id, Vec2 startPos, float radius, float speed);

    // Getters (used by World, CollisionResolver, Renderer)
    int id() const { return id_; }
    Vec2 position() const { return pos_; }
    Vec2 velocity() const { return vel_; }
    float radius() const { return radius_; }
    RobotState state() const { return state_; }
    float workTimer() const { return workTimer_; }
    const std::optional<Mission>& mission() const { return mission_; }
    bool isIdle() const { return state_ == RobotState::Idle; }

    // Point the robot is currently driving to (its own position if not moving).
    Vec2 target() const;

    // Idle -> ToPickup
    void assignMission(const Mission& m);

    // PARALLEL PHASE (const, thread-safe): desired next position
    RobotIntent computeIntent(const WorldSnapshot& snap, const SimConfig& cfg) const;

    // SERIAL COMMIT: move to intent.nextPos and run the state machine
    RobotEvent applyIntent(const RobotIntent& intent, const SimConfig& cfg);

private:
    int id_;
    Vec2 pos_;
    Vec2 vel_;
    float radius_;
    float speed_;
    RobotState state_ = RobotState::Idle;
    std::optional<Mission> mission_;
    float workTimer_ = 0.f;
};