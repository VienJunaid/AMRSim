/*
Author:  Vien Tran
Class:   ECE 4122
Last Date Modified: 12/06/2026
Description:
    SimConfig struct that holds every tunable simulation parameter
*/

// Config.hpp
// All tunable simulation parameters live in one struct so every class
// (World, Robot, Benchmark, Renderer) reads the same values.
#pragma once

#include <string>
#include <vector>

struct SimConfig
{
    // Fleet / threading
    int numRobots = 50;
    int numThreads = 0;          // 0 = use hardware_concurrency, 1 = serial baseline
    unsigned seed = 42;          // same seed -> same missions -> repeatable runs

    // Map (world units, 1 unit = 1 pixel at default zoom)
    float mapWidth = 1200.f;
    float mapHeight = 800.f;

    // Robot motion
    float robotRadius = 8.f;
    float robotSpeed = 80.f;      // units per second
    int sensorRays = 180;         // simulated 2D LIDAR: rays per sweep (2 deg resolution)
    float sensorRange = 80.f;     // LIDAR max range
    float avoidWeight = 1.5f;     // strength of the avoidance push
    float arriveTolerance = 2.f;  // "close enough" to a pickup/dropoff point
    float workDuration = 2.f;     // seconds spent "WORKING" at the pickup

    // Fixed timestep (seconds per tick)
    float dt = 1.f / 60.f;

    // Benchmark settings
    bool headless = false;
    int benchWarmup = 200;
    int benchTicks = 2000;
    std::vector<int> benchRobotCounts{10, 50, 100, 250};
    std::vector<int> benchThreadCounts{1, 2, 4, 8};
    std::string benchOutput = "results/bench.csv";
};


bool loadConfigFile(const std::string& path, SimConfig& cfg);

SimConfig parseArgs(int argc, char** argv);// Turns the requested thread count into a real one (0 -> hardware_concurrency).

int resolveThreadCount(int requested);