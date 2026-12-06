/*
Author:  Vien Tran
Class:   ECE 4122
Last Date Modified: 12/06/2026
Description:
    Minimal test helper macros for the unit tests
*/

// TestUtil.hpp
// Minimal test helper (no external framework needed on PACE-ICE).
#pragma once

#include <iostream>

inline int& testFailures()
{
    static int failures = 0;
    return failures;
}

#define CHECK(cond)                                                              \
    do                                                                           \
    {                                                                            \
        if (!(cond))                                                             \
        {                                                                        \
            std::cerr << "    FAIL " << __FILE__ << ":" << __LINE__ << "  " #cond "\n"; \
            ++testFailures();                                                    \
        }                                                                        \
    } while (0)