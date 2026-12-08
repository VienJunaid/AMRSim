/*
Author:  Vien Tran
Class:   ECE 4122
Last Date Modified: 12/06/2026
Description:
    Parses the config file and command-line flags into a SimConfig
*/

// Config.cpp
// Parses config/default.cfg and command-line flags into a SimConfig
#include "core/Config.hpp"

#include <algorithm>
#include <fstream>
#include <iostream>
#include <sstream>
#include <thread>

namespace
{
std::string trim(const std::string& s)
{
    const char* ws = " \t\r\n";
    std::size_t b = s.find_first_not_of(ws);
    if (b == std::string::npos)
        return "";
    std::size_t e = s.find_last_not_of(ws);
    return s.substr(b, e - b + 1);
}

// "10,50,100" -> {10, 50, 100}
std::vector<int> parseIntList(const std::string& s)
{
    std::vector<int> out;
    std::stringstream ss(s);
    std::string item;
    while (std::getline(ss, item, ','))
    {
        item = trim(item);
        if (!item.empty())
            out.push_back(std::stoi(item));
    }
    return out;
}

// Applies one key/value pair, return false if unknown key
bool applySetting(SimConfig& cfg, const std::string& key, const std::string& value)
{
    if (key == "robots")              cfg.numRobots = std::stoi(value);
    else if (key == "threads")        cfg.numThreads = std::stoi(value);
    else if (key == "seed")           cfg.seed = static_cast<unsigned>(std::stoul(value));
    else if (key == "width")          cfg.mapWidth = std::stof(value);
    else if (key == "height")         cfg.mapHeight = std::stof(value);
    else if (key == "radius")         cfg.robotRadius = std::stof(value);
    else if (key == "speed")          cfg.robotSpeed = std::stof(value);
    else if (key == "rays")           cfg.sensorRays = std::stoi(value);
    else if (key == "sensor-range")   cfg.sensorRange = std::stof(value);
    else if (key == "avoid-weight")   cfg.avoidWeight = std::stof(value);
    else if (key == "work")           cfg.workDuration = std::stof(value);
    else if (key == "dt")             cfg.dt = std::stof(value);
    else if (key == "warmup")         cfg.benchWarmup = std::stoi(value);
    else if (key == "ticks")          cfg.benchTicks = std::stoi(value);
    else if (key == "robots-list")    cfg.benchRobotCounts = parseIntList(value);
    else if (key == "threads-list")   cfg.benchThreadCounts = parseIntList(value);
    else if (key == "out")            cfg.benchOutput = value;
    else
        return false;
    return true;
}
} // namespace

bool loadConfigFile(const std::string& path, SimConfig& cfg)
{
    std::ifstream in(path);
    if (!in)
        return false;

    std::string line;
    while (std::getline(in, line))
    {
        line = trim(line);
        if (line.empty() || line[0] == '#')
            continue;
        std::size_t eq = line.find('=');
        if (eq == std::string::npos)
            continue;
        std::string key = trim(line.substr(0, eq));
        std::string value = trim(line.substr(eq + 1));
        if (!applySetting(cfg, key, value))
            std::cerr << "[config] unknown key in " << path << ": " << key << "\n";
    }
    return true;
}

SimConfig parseArgs(int argc, char** argv)
{
    SimConfig cfg;

    // 1) Optional config file. --config <path> overrides the default location
    std::string cfgPath = "config/default.cfg";
    for (int i = 1; i + 1 < argc; ++i)
        if (std::string(argv[i]) == "--config")
            cfgPath = argv[i + 1];
    loadConfigFile(cfgPath, cfg);

    // 2) Command-line flags win over the file
    for (int i = 1; i < argc; ++i)
    {
        std::string arg = argv[i];
        if (arg == "--test")     { continue; } // Handled in main().
        if (arg == "--headless") { cfg.headless = true; continue; }
        if (arg == "--config")   { ++i; continue; }
        if (arg.rfind("--", 0) != 0 || i + 1 >= argc)
        {
            std::cerr << "[config] ignoring argument: " << arg << "\n";
            continue;
        }
        std::string key = arg.substr(2);
        std::string value = argv[++i];
        if (!applySetting(cfg, key, value))
            std::cerr << "[config] unknown flag: " << arg << "\n";
    }
    return cfg;
}

int resolveThreadCount(int requested)
{
    if (requested > 0)
        return requested;
    unsigned hw = std::thread::hardware_concurrency();
    return hw == 0 ? 1 : static_cast<int>(hw);
}
