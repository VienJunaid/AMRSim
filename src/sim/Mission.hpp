/*
Author:  Vien Tran
Class:   ECE 4122
Last Date Modified: 12/06/2026
Description:
    Mission struct for one pickup-and-delivery job
*/

// Mission.hpp
// One pickup-and-delivery job handed out by the MissionDispatcher.
#pragma once

#include "core/Vec2.hpp"

enum class MissionStatus
{
    Pending,    // waiting in the dispatcher queue
    Assigned,   // a robot is driving to the pickup
    PickedUp,   // robot finished WORKING and is driving to the dropoff
    Completed   // delivered
};

struct Mission
{
    int id = -1;
    Vec2 pickup;
    Vec2 dropoff;
    MissionStatus status = MissionStatus::Pending;
    int robotId = -1;          // -1 until assigned

    // Simulation-time timestamps (seconds) for stats
    double createdAt = 0.0;
    double assignedAt = 0.0;
    double pickedUpAt = 0.0;
    double completedAt = 0.0;
};

const char* toString(MissionStatus s);