/*
Author:  Vien Tran
Class:   ECE 4122
Last Date Modified: 12/06/2026
Description:
    Declares the central FIFO mission queue
*/

// MissionDispatcher.hpp
// Central mission queue. Idle robots ask it for the next mission (FIFO),
// and report back when they pick up and deliver
#pragma once

#include "sim/Map.hpp"
#include "sim/Mission.hpp"

#include <deque>
#include <map>
#include <mutex>
#include <optional>
#include <random>
#include <vector>

class MissionDispatcher
{
public:
    explicit MissionDispatcher(unsigned seed);

    // Creates `count` new random missions and appends them to the queue
    void generateMissions(int count, const Map& map, double now, float margin);

    // Adds missions until at least `target` are pending
    void topUp(int target, const Map& map, double now, float margin);

    // Pops the next pending mission for this robot, or nullopt if empty
    std::optional<Mission> requestMission(int robotId, double now);

    void markPickedUp(int missionId, double now);
    void completeMission(int missionId, double now);

    // Copies for the renderer / stats (cheap at our sizes)
    std::vector<Mission> pendingMissions() const;
    std::vector<Mission> activeMissions() const;
    std::size_t pendingCount() const;
    int completedCount() const;
    double averageCompletionTime() const;   // seconds from created -> delivered

private:
    mutable std::mutex mutex_;       // makes every public call thread-safe
    std::deque<Mission> pending_;
    std::map<int, Mission> active_;  // std::map -> deterministic iteration order
    std::mt19937 rng_;
    int nextId_ = 0;
    int completed_ = 0;
    double totalCompletionTime_ = 0.0;
};