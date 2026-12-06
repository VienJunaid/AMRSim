/*
Author:  Vien Tran
Class:   ECE 4122
Last Date Modified: 12/06/2026
Description:
    Runs the serial vs. thread pool timing sweep and writes the results CSV
*/

// Benchmark.cpp
#include "bench/Benchmark.hpp"

#include "sim/World.hpp"

#include <algorithm>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <numeric>

namespace
{
BenchResult runOne(const SimConfig& base, int robots, int threads)
{
    SimConfig cfg = base;
    cfg.numRobots = robots;
    cfg.numThreads = threads;

    World world(cfg);   // same seed every time -> same missions

    for (int i = 0; i < cfg.benchWarmup; ++i)
        world.step();

    std::vector<double> tickMs, parMs, colMs;
    tickMs.reserve(cfg.benchTicks);
    for (int i = 0; i < cfg.benchTicks; ++i)
    {
        world.step();
        tickMs.push_back(world.stats().lastTickMs);
        parMs.push_back(world.stats().lastParallelMs);
        colMs.push_back(world.stats().lastCollisionMs);
    }

    auto mean = [](const std::vector<double>& v) {
        return std::accumulate(v.begin(), v.end(), 0.0) / static_cast<double>(v.size());
    };

    BenchResult r;
    r.robots = robots;
    r.threads = world.threadCount();
    r.meanMs = mean(tickMs);
    r.parallelMs = mean(parMs);
    r.collisionMs = mean(colMs);
    std::vector<double> sorted = tickMs;
    std::sort(sorted.begin(), sorted.end());
    r.medianMs = sorted[sorted.size() / 2];
    r.ticksPerSec = r.meanMs > 0.0 ? 1000.0 / r.meanMs : 0.0;
    r.missionsCompleted = world.stats().missionsCompleted;
    return r;
}
} // namespace

std::vector<BenchResult> runBenchmark(const SimConfig& cfg)
{
    // Always include the serial baseline first so speedup can be computed.
    std::vector<int> threadCounts = cfg.benchThreadCounts;
    threadCounts.erase(std::remove(threadCounts.begin(), threadCounts.end(), 1), threadCounts.end());
    threadCounts.insert(threadCounts.begin(), 1);

    std::vector<BenchResult> results;
    for (int robots : cfg.benchRobotCounts)
    {
        double serialMs = 0.0;
        for (int threads : threadCounts)
        {
            std::cout << "  running robots=" << robots << " threads=" << threads << " ..." << std::flush;
            BenchResult r = runOne(cfg, robots, threads);
            if (threads == 1)
                serialMs = r.meanMs;
            r.speedup = r.meanMs > 0.0 ? serialMs / r.meanMs : 0.0;
            std::cout << " " << std::fixed << std::setprecision(4) << r.meanMs << " ms/tick\n";
            results.push_back(r);
        }
    }
    return results;
}

void printResults(const std::vector<BenchResult>& results)
{
    std::cout << "\n"
              << std::setw(7) << "robots" << std::setw(9) << "threads"
              << std::setw(12) << "mean_ms" << std::setw(12) << "median_ms"
              << std::setw(12) << "tps" << std::setw(13) << "parallel_ms"
              << std::setw(14) << "collision_ms" << std::setw(9) << "speedup" << "\n";
    for (const auto& r : results)
    {
        std::cout << std::fixed
                  << std::setw(7) << r.robots << std::setw(9) << r.threads
                  << std::setprecision(4) << std::setw(12) << r.meanMs << std::setw(12) << r.medianMs
                  << std::setprecision(1) << std::setw(12) << r.ticksPerSec
                  << std::setprecision(4) << std::setw(13) << r.parallelMs << std::setw(14) << r.collisionMs
                  << std::setprecision(2) << std::setw(9) << r.speedup << "\n";
    }
}

bool writeCsv(const std::vector<BenchResult>& results, const std::string& path)
{
    std::filesystem::path p(path);
    if (p.has_parent_path())
        std::filesystem::create_directories(p.parent_path());

    std::ofstream out(path);
    if (!out)
        return false;

    out << "robots,threads,mean_ms,median_ms,tps,parallel_ms,collision_ms,speedup,missions_completed\n";
    out << std::fixed << std::setprecision(6);
    for (const auto& r : results)
    {
        out << r.robots << ',' << r.threads << ',' << r.meanMs << ',' << r.medianMs << ','
            << r.ticksPerSec << ',' << r.parallelMs << ',' << r.collisionMs << ','
            << r.speedup << ',' << r.missionsCompleted << '\n';
    }
    return true;
}