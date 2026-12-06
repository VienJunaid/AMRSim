/*
Author:  Vien Tran
Class:   ECE 4122
Last Date Modified: 12/06/2026
Description:
    Unit tests for the CollisionResolver
*/

// test_collision.cpp
#include "TestUtil.hpp"

#include "sim/CollisionResolver.hpp"

#include <cmath>
#include <vector>

namespace
{
bool anyOverlap(const std::vector<RobotIntent>& intents, float minDist)
{
    for (std::size_t i = 0; i < intents.size(); ++i)
        for (std::size_t j = i + 1; j < intents.size(); ++j)
            if (distance(intents[i].nextPos, intents[j].nextPos) < minDist - 1e-3f)
                return true;
    return false;
}
} // namespace

void runCollisionTests()
{
    SimConfig cfg;
    float r = cfg.robotRadius;
    CollisionResolver resolver(cfg.mapWidth, cfg.mapHeight, r);

    Mission m;
    m.pickup = Vec2(600.f, 100.f);
    m.dropoff = Vec2(600.f, 300.f);

    // Case 1: two equal robots want almost the same spot -> pushed apart equally.
    {
        std::vector<Robot> robots{Robot(0, Vec2(80.f, 100.f), r, cfg.robotSpeed),
                                  Robot(1, Vec2(125.f, 100.f), r, cfg.robotSpeed)};
        std::vector<RobotIntent> intents(2);
        intents[0].nextPos = Vec2(100.f, 100.f);
        intents[1].nextPos = Vec2(104.f, 100.f);
        int fixes = resolver.resolve(robots, intents);
        CHECK(fixes > 0);
        CHECK(!anyOverlap(intents, 2.f * r));
        float moved0 = distance(intents[0].nextPos, Vec2(100.f, 100.f));
        float moved1 = distance(intents[1].nextPos, Vec2(104.f, 100.f));
        CHECK(std::fabs(moved0 - moved1) < 1e-3f);
    }

    // Case 2: an idle robot yields more than a busy one.
    {
        std::vector<Robot> robots{Robot(0, Vec2(80.f, 100.f), r, cfg.robotSpeed),
                                  Robot(1, Vec2(125.f, 100.f), r, cfg.robotSpeed)};
        robots[1].assignMission(m);   // robot 1 is ToPickup, robot 0 is Idle
        std::vector<RobotIntent> intents(2);
        intents[0].nextPos = Vec2(100.f, 100.f);
        intents[1].nextPos = Vec2(104.f, 100.f);
        resolver.resolve(robots, intents);
        CHECK(!anyOverlap(intents, 2.f * r));
        float movedIdle = distance(intents[0].nextPos, Vec2(100.f, 100.f));
        float movedBusy = distance(intents[1].nextPos, Vec2(104.f, 100.f));
        CHECK(movedIdle > movedBusy);
    }

    // Case 3: a Working (parked) robot never gets pushed.
    {
        std::vector<Robot> robots{Robot(0, Vec2(600.f, 100.f), r, cfg.robotSpeed),
                                  Robot(1, Vec2(630.f, 100.f), r, cfg.robotSpeed)};
        robots[0].assignMission(m);
        // Drive robot 0 onto its pickup so it switches to Working.
        RobotIntent arrive;
        arrive.nextPos = m.pickup;
        robots[0].applyIntent(arrive, cfg);
        CHECK(robots[0].state() == RobotState::Working);

        std::vector<RobotIntent> intents(2);
        intents[0].nextPos = robots[0].position();
        intents[1].nextPos = Vec2(610.f, 100.f);   // drives into the parked robot
        resolver.resolve(robots, intents);
        CHECK(intents[0].nextPos == m.pickup);
        CHECK(!anyOverlap(intents, 2.f * r));
    }

    // Case 4: a pile-up of 5 robots on top of each other gets fully separated.
    {
        std::vector<Robot> robots;
        std::vector<RobotIntent> intents;
        for (int i = 0; i < 5; ++i)
        {
            robots.emplace_back(i, Vec2(400.f + i * 2.f, 400.f + (i % 2) * 2.f), r, cfg.robotSpeed);
            RobotIntent in;
            in.nextPos = robots.back().position();
            intents.push_back(in);
        }
        for (int pass = 0; pass < 10 && anyOverlap(intents, 2.f * r); ++pass)
            resolver.resolve(robots, intents);
        CHECK(!anyOverlap(intents, 2.f * r));
    }
}