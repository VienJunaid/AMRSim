/*
Author:  Vien Tran
Class:   ECE 4122
Last Date Modified: 12/06/2026
Description:
    Declares the serial collision pass that pushes overlapping robots apart
*/

// CollisionResolver.hpp
// The single serial synchronization pass that runs after all intents are
// computed. Overlapping robots are pushed apart (split by priority) for up
// to maxIters rounds, so no two robots' NEXT positions overlap. Robots are
// also kept inside the walls during the solve, so a wall push can't undo it.
#pragma once

#include "sim/Robot.hpp"

#include <vector>

class CollisionResolver
{
public:
    CollisionResolver(float mapWidth, float mapHeight, float robotRadius, int maxIters = 8);

    // Fixes intents[i].nextPos in place. Returns how many overlaps were fixed.
    int resolve(const std::vector<Robot>& robots, std::vector<RobotIntent>& intents);

private:
    // How easily a robot gets pushed: 0 = immovable, bigger = yields more
    static float pushWeight(const Robot& r);

    void buildGrid(const std::vector<RobotIntent>& intents);
    int cellIndex(int cx, int cy) const { return cy * cols_ + cx; }
    int cellX(float x) const;
    int cellY(float y) const;
    Vec2 keepInside(const Vec2& p) const;   // walls are part of the solve

    float mapWidth_;
    float mapHeight_;
    float radius_;
    float minDist_;     // 2 * radius
    float cellSize_;
    int cols_;
    int rows_;
    int maxIters_;
    std::vector<std::vector<int>> cells_;   // robot indices bucketed by cell
};