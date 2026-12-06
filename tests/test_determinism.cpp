/*
Author:  Vien Tran
Class:   ECE 4122
Last Date Modified: 12/06/2026
Description:
    Checks that serial and multithreaded runs give identical results
*/

// test_determinism.cpp
// Same seed, serial vs. 8 threads: every robot must end up in EXACTLY the
// same place. If the parallel phase had a data race, this would fail
#include "TestUtil.hpp"

#include "sim/World.hpp"

void runDeterminismTests()
{
    SimConfig cfg;
    cfg.numRobots = 100;
    cfg.seed = 123;
    const int ticks = 1800;   // 30 s of simulated time

    SimConfig serialCfg = cfg;
    serialCfg.numThreads = 1;
    SimConfig parallelCfg = cfg;
    parallelCfg.numThreads = 8;

    World serial(serialCfg);
    World parallel(parallelCfg);
    CHECK(serial.threadCount() == 1);
    CHECK(parallel.threadCount() == 8);

    for (int t = 0; t < ticks; ++t)
    {
        serial.step();
        parallel.step();
    }

    bool samePositions = true;
    bool sameStates = true;
    for (std::size_t i = 0; i < serial.robots().size(); ++i)
    {
        if (serial.robots()[i].position() != parallel.robots()[i].position())
            samePositions = false;
        if (serial.robots()[i].state() != parallel.robots()[i].state())
            sameStates = false;
    }
    CHECK(samePositions);
    CHECK(sameStates);
    CHECK(serial.stats().missionsCompleted == parallel.stats().missionsCompleted);

    // Sanity: the fleet actually gets work done.
    CHECK(serial.stats().missionsCompleted > 0);
    std::cout << "    missions completed in " << ticks * cfg.dt << " s: "
              << serial.stats().missionsCompleted << "\n";
}