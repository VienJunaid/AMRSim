/*
Author:  Vien Tran
Class:   ECE 4122
Last Date Modified: 12/06/2026
Description:
    World implementation (tick pipeline)
*/

// World.cpp
#include "sim/World.hpp"

#include "threading/ParallelFor.hpp"

#include <chrono>
#include <cmath>

namespace
{
using Clock = std::chrono::steady_clock;

double msBetween(Clock::time_point a, Clock::time_point b)
{
    return std::chrono::duration<double, std::milli>(b - a).count();
}
} // namespace

World::World(const SimConfig& cfg)
    : cfg_(cfg),
      map_(cfg.mapWidth, cfg.mapHeight),
      dispatcher_(cfg.seed),
      resolver_(cfg.mapWidth, cfg.mapHeight, cfg.robotRadius),
      spawnRng_(cfg.seed + 1)
{
    // LIDAR ray directions never change, so compute the cos/sin table once.
    const float twoPi = 6.28318530718f;
    for (int k = 0; k < cfg_.sensorRays; ++k)
    {
        float angle = twoPi * static_cast<float>(k) / static_cast<float>(cfg_.sensorRays);
        snapshot_.rayDirs.emplace_back(std::cos(angle), std::sin(angle));
    }

    addRobots(cfg_.numRobots);
    setThreadCount(cfg_.numThreads);
}

void World::setThreadCount(int n)
{
    int threads = resolveThreadCount(n);
    if (threads <= 1)
        pool_.reset();                       // serial baseline
    else if (!pool_ || static_cast<int>(pool_->size()) != threads)
        pool_ = std::make_unique<ThreadPool>(static_cast<unsigned>(threads));
}

int World::threadCount() const
{
    return pool_ ? static_cast<int>(pool_->size()) : 1;
}

// Random spot on the floor that is at least 3 radii from every existing robot
// (so nobody overlaps at t = 0). Seeded, so every run spawns the same way.
Vec2 World::spawnPoint()
{
    float minGap = 3.f * cfg_.robotRadius;
    Vec2 p;
    for (int attempt = 0; attempt < 200; ++attempt)
    {
        p = map_.randomFreePoint(spawnRng_, 2.f * cfg_.robotRadius);
        bool clear = true;
        for (const auto& r : robots_)
        {
            if (distance(p, r.position()) < minGap)
            {
                clear = false;
                break;
            }
        }
        if (clear)
            break;
    }
    return p;   // after 200 tries the map is packed; the collision pass will push it out
}

void World::addRobots(int n)
{
    for (int k = 0; k < n; ++k)
    {
        int id = static_cast<int>(robots_.size());
        robots_.emplace_back(id, spawnPoint(), cfg_.robotRadius, cfg_.robotSpeed);
    }
    intents_.resize(robots_.size());
    snapshot_.positions.resize(robots_.size());
}

// Step 1 (serial): hand the next missions to idle robots.
void World::dispatchIdleRobots()
{
    float margin = 2.f * cfg_.robotRadius;
    dispatcher_.topUp(static_cast<int>(robots_.size()), map_, stats_.simTime, margin);

    for (auto& r : robots_)
    {
        if (!r.isIdle())
            continue;
        if (auto m = dispatcher_.requestMission(r.id(), stats_.simTime))
            r.assignMission(*m);
    }
}

// Step 2 (serial): read-only copy of positions for the parallel phase.
void World::takeSnapshot()
{
    for (std::size_t i = 0; i < robots_.size(); ++i)
        snapshot_.positions[i] = robots_[i].position();
}

// Step 3 (PARALLEL): every robot computes its intent independently.
// Each worker writes ONLY intents_[begin..end) and only reads const data,
// so no locks are needed.
void World::computeIntents()
{
    parallelFor(pool_.get(), robots_.size(), [this](std::size_t begin, std::size_t end) {
        for (std::size_t i = begin; i < end; ++i)
            intents_[i] = robots_[i].computeIntent(snapshot_, cfg_);
    });
}

// Step 5 (serial): apply intents and tell the dispatcher what happened.
void World::commit()
{
    for (std::size_t i = 0; i < robots_.size(); ++i)
    {
        Robot& r = robots_[i];
        int missionId = r.mission() ? r.mission()->id : -1;

        RobotEvent ev = r.applyIntent(intents_[i], cfg_);

        if (ev == RobotEvent::FinishedWork)
            dispatcher_.markPickedUp(missionId, stats_.simTime);
        else if (ev == RobotEvent::ArrivedAtDropoff)
            dispatcher_.completeMission(missionId, stats_.simTime);
    }
}

void World::step()
{
    auto t0 = Clock::now();

    dispatchIdleRobots();   // 1. serial
    takeSnapshot();         // 2. serial

    auto t1 = Clock::now();
    computeIntents();       // 3. PARALLEL (barrier at the end)
    auto t2 = Clock::now();

    // 4. serial: keep everyone inside the walls, then resolve collisions
    for (auto& in : intents_)
        in.nextPos = map_.clamp(in.nextPos, cfg_.robotRadius);
    stats_.collisionsLastTick = resolver_.resolve(robots_, intents_);
    for (std::size_t i = 0; i < intents_.size(); ++i)   // real velocity = actual displacement
        intents_[i].velocity = (intents_[i].nextPos - robots_[i].position()) * (1.f / cfg_.dt);
    auto t3 = Clock::now();

    commit();               // 5. serial

    // 6. stats
    stats_.tick++;
    stats_.simTime += cfg_.dt;
    stats_.missionsCompleted = dispatcher_.completedCount();
    auto t4 = Clock::now();
    stats_.lastParallelMs = msBetween(t1, t2);
    stats_.lastCollisionMs = msBetween(t2, t3);
    stats_.lastTickMs = msBetween(t0, t4);
}