/*
Author:  Vien Tran
Class:   ECE 4122
Last Date Modified: 12/06/2026
Description:
    Entry point for the headless benchmark (amrsim_bench)
*/

// bench_main.cpp
// Headless benchmark: no window, no SFML. Safe to run on a PACE-ICE compute node.
//   ./amrsim_bench --robots-list 10,50,100,250 --threads-list 1,2,4,8 --ticks 2000
#include "bench/Benchmark.hpp"
#include "core/Config.hpp"

#include <iostream>
#include <thread>


// This is an example right now
int main(int argc, char** argv)
{
    SimConfig cfg = parseArgs(argc, argv);

    std::cout << "AMRSim benchmark  (hardware threads: " << std::thread::hardware_concurrency()
              << ", warmup " << cfg.benchWarmup << ", measured ticks " << cfg.benchTicks << ")\n";

    std::vector<BenchResult> results = runBenchmark(cfg);
    printResults(results);

    if (writeCsv(results, cfg.benchOutput))
        std::cout << "\nWrote " << cfg.benchOutput << "\n";
    else
    {
        std::cerr << "Could not write " << cfg.benchOutput << "\n";
        return 1;
    }
    return 0;
}