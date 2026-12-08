/*
Author:  Vien Tran
Class:   ECE 4122
Last Date Modified: 12/06/2026
Description:
    MissionDispatcher implementation
*/

// MissionDispatcher.cpp
#include "sim/MissionDispatcher.hpp"

MissionDispatcher::MissionDispatcher(unsigned seed) : rng_(seed) {}

void MissionDispatcher::generateMissions(int count, const Map& map, double now, float margin)
{
    std::lock_guard<std::mutex> lock(mutex_);
    for (int i = 0; i < count; ++i)
    {
        Mission m;
        m.id = nextId_++;
        m.pickup = map.randomFreePoint(rng_, margin);
        m.dropoff = map.randomFreePoint(rng_, margin);
        m.createdAt = now;
        pending_.push_back(m);
    }
}

void MissionDispatcher::topUp(int target, const Map& map, double now, float margin)
{
    int missing;
    {
        std::lock_guard<std::mutex> lock(mutex_);
        missing = target - static_cast<int>(pending_.size());
    }
    if (missing > 0)
        generateMissions(missing, map, now, margin);
}

std::optional<Mission> MissionDispatcher::requestMission(int robotId, double now)
{
    std::lock_guard<std::mutex> lock(mutex_);
    if (pending_.empty())
        return std::nullopt;

    Mission m = pending_.front();
    pending_.pop_front();
    m.status = MissionStatus::Assigned;
    m.robotId = robotId;
    m.assignedAt = now;
    active_[m.id] = m;
    return m;
}

void MissionDispatcher::markPickedUp(int missionId, double now)
{
    std::lock_guard<std::mutex> lock(mutex_);
    auto it = active_.find(missionId);
    if (it == active_.end())
        return;
    it->second.status = MissionStatus::PickedUp;
    it->second.pickedUpAt = now;
}

void MissionDispatcher::completeMission(int missionId, double now)
{
    std::lock_guard<std::mutex> lock(mutex_);
    auto it = active_.find(missionId);
    if (it == active_.end())
        return;
    totalCompletionTime_ += now - it->second.createdAt;
    ++completed_;
    active_.erase(it);
}

std::vector<Mission> MissionDispatcher::pendingMissions() const
{
    std::lock_guard<std::mutex> lock(mutex_);
    return std::vector<Mission>(pending_.begin(), pending_.end());
}

std::vector<Mission> MissionDispatcher::activeMissions() const
{
    std::lock_guard<std::mutex> lock(mutex_);
    std::vector<Mission> out;
    out.reserve(active_.size());
    for (const auto& kv : active_)
        out.push_back(kv.second);
    return out;
}

std::size_t MissionDispatcher::pendingCount() const
{
    std::lock_guard<std::mutex> lock(mutex_);
    return pending_.size();
}

int MissionDispatcher::completedCount() const
{
    std::lock_guard<std::mutex> lock(mutex_);
    return completed_;
}

double MissionDispatcher::averageCompletionTime() const
{
    std::lock_guard<std::mutex> lock(mutex_);
    return completed_ == 0 ? 0.0 : totalCompletionTime_ / completed_;
}