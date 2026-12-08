/*
Author:  Vien Tran
Class:   ECE 4122
Last Date Modified: 12/06/2026
Description:
    Declares the benchmark that times World::step() for each robot/thread count
*/

// Benchmark.hpp
// Times World::step() for every (robot count, thread count) pair and writes
// a CSV for the report: single-threaded baseline vs. thread pool.
#pragma once

#include "core/Config.hpp"

#include <string>
#include <vector>

struct BenchResult
{
    int robots = 0;
    int threads = 0;
    double meanMs = 0.0;        // average whole-tick time
    double medianMs = 0.0;
    double ticksPerSec = 0.0;
    double parallelMs = 0.0;    // average intent-phase time
    double collisionMs = 0.0;   // average collision-pass time
    double speedup = 1.0;       // serial meanMs / this meanMs
    int missionsCompleted = 0;
};

// Runs the whole sweep described by cfg.benchRobotCounts x cfg.benchThreadCounts.
std::vector<BenchResult> runBenchmark(const SimConfig& cfg);

void printResults(const std::vector<BenchResult>& results);
bool writeCsv(const std::vector<BenchResult>& results, const std::string& path);