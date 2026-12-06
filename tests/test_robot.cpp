/*
Author:  Vien Tran
Class:   ECE 4122
Last Date Modified: 12/06/2026
Description:
    Unit tests for the Robot state machine
*/

// test_robot.cpp
// Drives one robot through a full mission and checks every state transition.
#include "TestUtil.hpp"

#include "sim/Robot.hpp"

#include <vector>

void runRobotTests()
{
    SimConfig cfg;
    Robot robot(0, Vec2(100.f, 100.f), cfg.robotRadius, cfg.robotSpeed);
    CHECK(robot.state() == RobotState::Idle);

    Mission m;
    m.id = 7;
    m.pickup = Vec2(150.f, 100.f);
    m.dropoff = Vec2(150.f, 200.f);
    robot.assignMission(m);
    CHECK(robot.state() == RobotState::ToPickup);
    CHECK(robot.target() == m.pickup);

    WorldSnapshot snap;
    snap.positions.resize(1);

    std::vector<RobotEvent> events;
    int workTicks = 0;
    for (int tick = 0; tick < 2000 && events.size() < 3; ++tick)
    {
        snap.positions[0] = robot.position();
        RobotIntent intent = robot.computeIntent(snap, cfg);
        if (robot.state() == RobotState::Working)
            ++workTicks;
        RobotEvent ev = robot.applyIntent(intent, cfg);
        if (ev != RobotEvent::None)
            events.push_back(ev);
    }

    CHECK(events.size() == 3);
    if (events.size() == 3)
    {
        CHECK(events[0] == RobotEvent::ArrivedAtPickup);
        CHECK(events[1] == RobotEvent::FinishedWork);
        CHECK(events[2] == RobotEvent::ArrivedAtDropoff);
    }
    CHECK(robot.state() == RobotState::Idle);
    CHECK(!robot.mission().has_value());
    CHECK(distance(robot.position(), m.dropoff) <= cfg.arriveTolerance);

    // Working should last ~workDuration seconds (within one tick).
    float workedSeconds = workTicks * cfg.dt;
    CHECK(workedSeconds >= cfg.workDuration - cfg.dt && workedSeconds <= cfg.workDuration + 2 * cfg.dt);
}