/*
Author:  Vien Tran
Class:   ECE 4122
Last Date Modified: 12/06/2026
Description:
    CollisionResolver implementation
*/

// CollisionResolver.cpp
#include "sim/CollisionResolver.hpp"

#include <algorithm>
#include <cmath>

CollisionResolver::CollisionResolver(float mapWidth, float mapHeight, float robotRadius, int maxIters)
    : mapWidth_(mapWidth), mapHeight_(mapHeight), radius_(robotRadius),
      minDist_(2.f * robotRadius), cellSize_(2.f * robotRadius), maxIters_(maxIters)
{
    cols_ = std::max(1, static_cast<int>(std::ceil(mapWidth / cellSize_)));
    rows_ = std::max(1, static_cast<int>(std::ceil(mapHeight / cellSize_)));
    cells_.resize(static_cast<std::size_t>(cols_) * rows_);
}

float CollisionResolver::pushWeight(const Robot& r)
{
    switch (r.state())
    {
    case RobotState::Working:   return 0.f;   // parked at a pickup: acts like a wall
    case RobotState::ToDropoff: return 1.f;   // carrying a load: yields least
    case RobotState::ToPickup:  return 2.f;
    case RobotState::Idle:      return 4.f;   // idle robots get out of the way
    }
    return 1.f;
}

int CollisionResolver::cellX(float x) const
{
    return std::clamp(static_cast<int>(x / cellSize_), 0, cols_ - 1);
}

int CollisionResolver::cellY(float y) const
{
    return std::clamp(static_cast<int>(y / cellSize_), 0, rows_ - 1);
}

Vec2 CollisionResolver::keepInside(const Vec2& p) const
{
    return Vec2(std::clamp(p.x, radius_, mapWidth_ - radius_),
                std::clamp(p.y, radius_, mapHeight_ - radius_));
}

void CollisionResolver::buildGrid(const std::vector<RobotIntent>& intents)
{
    for (auto& c : cells_)
        c.clear();
    for (std::size_t i = 0; i < intents.size(); ++i)
    {
        const Vec2& p = intents[i].nextPos;
        cells_[cellIndex(cellX(p.x), cellY(p.y))].push_back(static_cast<int>(i));
    }
}

int CollisionResolver::resolve(const std::vector<Robot>& robots, std::vector<RobotIntent>& intents)
{
    int fixes = 0;

    for (int iter = 0; iter < maxIters_; ++iter)
    {
        bool anyOverlap = false;
        buildGrid(intents);   // broad phase: bucket next positions into cells

        for (std::size_t i = 0; i < intents.size(); ++i)
        {
            int cx = cellX(intents[i].nextPos.x);
            int cy = cellY(intents[i].nextPos.y);

            // Narrow phase: only robots in the 3x3 block of neighboring cells
            // can possibly overlap (cell size = robot diameter).
            for (int ny = std::max(0, cy - 1); ny <= std::min(rows_ - 1, cy + 1); ++ny)
            {
                for (int nx = std::max(0, cx - 1); nx <= std::min(cols_ - 1, cx + 1); ++nx)
                {
                    for (int jj : cells_[cellIndex(nx, ny)])
                    {
                        std::size_t j = static_cast<std::size_t>(jj);
                        if (j <= i)
                            continue;   // check each pair once

                        Vec2 delta = intents[j].nextPos - intents[i].nextPos;
                        float d = delta.length();
                        if (d >= minDist_)
                            continue;

                        anyOverlap = true;
                        ++fixes;

                        // Split the correction by push weight (who yields more).
                        float wi = pushWeight(robots[i]);
                        float wj = pushWeight(robots[j]);
                        if (wi + wj == 0.f)   // both parked: share it
                            wi = wj = 1.f;
                        float shareI = wi / (wi + wj);
                        float shareJ = wj / (wi + wj);

                        // Direction from i to j (pick one if they're exactly on top of each other).
                        Vec2 n = (d > 1e-4f) ? delta * (1.f / d) : Vec2(1.f, 0.f);
                        float overlap = (minDist_ - d) + 0.01f;   // tiny extra so they end up just apart

                        intents[i].nextPos = keepInside(intents[i].nextPos - n * (overlap * shareI));
                        intents[j].nextPos = keepInside(intents[j].nextPos + n * (overlap * shareJ));
                    }
                }
            }
        }

        if (!anyOverlap)
            break;
    }
    return fixes;
}