/*
Author:  Vien Tran
Class:   ECE 4122
Last Date Modified: 12/06/2026
Description:
    Unit tests for the MissionDispatcher
*/

// test_dispatcher.cpp
#include "TestUtil.hpp"

#include "sim/MissionDispatcher.hpp"

#include <set>

void runDispatcherTests()
{
    Map map(1200.f, 800.f);
    MissionDispatcher dispatcher(42);
    dispatcher.generateMissions(3, map, 0.0, 16.f);
    CHECK(dispatcher.pendingCount() == 3);

    // FIFO: ids come out in creation order, and nobody gets the same mission twice.
    std::set<int> ids;
    for (int robotId = 0; robotId < 3; ++robotId)
    {
        auto m = dispatcher.requestMission(robotId, 1.0);
        CHECK(m.has_value());
        if (m)
        {
            CHECK(m->id == robotId);
            CHECK(m->robotId == robotId);
            CHECK(m->status == MissionStatus::Assigned);
            CHECK(map.contains(m->pickup) && map.contains(m->dropoff));
            ids.insert(m->id);
        }
    }
    CHECK(ids.size() == 3);

    // Queue empty now.
    CHECK(!dispatcher.requestMission(3, 1.0).has_value());
    CHECK(dispatcher.activeMissions().size() == 3);

    // Lifecycle bookkeeping.
    dispatcher.markPickedUp(0, 2.0);
    CHECK(dispatcher.activeMissions()[0].status == MissionStatus::PickedUp);
    dispatcher.completeMission(0, 5.0);
    CHECK(dispatcher.completedCount() == 1);
    CHECK(dispatcher.activeMissions().size() == 2);
    CHECK(dispatcher.averageCompletionTime() == 5.0);

    // topUp refills to the target.
    dispatcher.topUp(4, map, 6.0, 16.f);
    CHECK(dispatcher.pendingCount() == 4);
}