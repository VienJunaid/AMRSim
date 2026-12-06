/*
Author:  Vien Tran
Class:   ECE 4122
Last Date Modified: 12/06/2026
Description:
    Declares the World class that owns the simulation and runs each tick
*/

// World.hpp
// Owns the whole simulation and runs one tick per step().
//
// PUBLIC INTERFACE IS SHARED WITH NABIL: Renderer/Hud/App only use the
// const accessors + setThreadCount/addRobots below. Agree before changing them.
#pragma once

#include "core/Config.hpp"
#include "sim/CollisionResolver.hpp"
#include "sim/Map.hpp"
#include "sim/MissionDispatcher.hpp"
#include "sim/Robot.hpp"
#include "threading/ThreadPool.hpp"

#include <memory>
#include <random>
#include <vector>

struct WorldStats
{
    long long tick = 0;
    double simTime = 0.0;          // seconds of simulated time
    int collisionsLastTick = 0;
    int missionsCompleted = 0;
    double lastTickMs = 0.0;       // whole step()
    double lastParallelMs = 0.0;   // intent phase only
    double lastCollisionMs = 0.0;  // collision pass only
};

class World
{
public:
    explicit World(const SimConfig& cfg);

    // Advance the simulation by cfg.dt.
    void step();

    // 1 = serial baseline; >1 = thread pool of that size; 0 = hardware threads.
    void setThreadCount(int n);
    int threadCount() const;

    // Spawn more robots at run time (App's "R" key)
    void addRobots(int n);

    // ---- Read-only accessors for Renderer / Hud / Benchmark ----
    const std::vector<Robot>& robots() const { return robots_; }
    const Map& map() const { return map_; }
    const SimConfig& config() const { return cfg_; }
    const WorldStats& stats() const { return stats_; }
    std::vector<Mission> pendingMissions() const { return dispatcher_.pendingMissions(); }
    std::vector<Mission> activeMissions() const { return dispatcher_.activeMissions(); }

private:
    void dispatchIdleRobots();
    void takeSnapshot();
    void computeIntents();
    void commit();
    Vec2 spawnPoint();

    SimConfig cfg_;
    Map map_;
    MissionDispatcher dispatcher_;
    CollisionResolver resolver_;
    std::vector<Robot> robots_;
    std::vector<RobotIntent> intents_;    // one slot per robot, reused every tick
    WorldSnapshot snapshot_;
    std::unique_ptr<ThreadPool> pool_;    // null -> serial
    WorldStats stats_;
    std::mt19937 spawnRng_;               // separate RNG so spawning doesn't change missions
};