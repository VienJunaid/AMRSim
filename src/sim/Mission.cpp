/*
Author:  Vien Tran
Class:   ECE 4122
Last Date Modified: 12/06/2026
Description:
    Mission helper functions
*/

// Mission.cpp
#include "sim/Mission.hpp"

const char* toString(MissionStatus s) {
    switch(s) {
        case MissionStatus::Pending: return "Pending";
        case MissionStatus::Assigned: return "Assigned";
        case MissionStatus::PickedUp: return "PickedUp";
        case MissionStatus::Completed: return "Completed";  
    }
    return "Unknown";
}