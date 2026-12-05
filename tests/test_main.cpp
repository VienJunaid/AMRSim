// test_main.cpp
// Runs every test group and returns non-zero if anything failed (so ctest sees it).
#include "TestUtil.hpp"

#include <iostream>

void runRobotTests();
void runDispatcherTests();
void runCollisionTests();
void runDeterminismTests();

int main()
{
    std::cout << "[robot]\n";       runRobotTests();
    std::cout << "[dispatcher]\n";  runDispatcherTests();
    std::cout << "[collision]\n";   runCollisionTests();
    std::cout << "[determinism]\n"; runDeterminismTests();

    if (testFailures() == 0)
    {
        std::cout << "\nALL TESTS PASSED\n";
        return 0;
    }
    std::cout << "\n" << testFailures() << " CHECK(s) FAILED\n";
    return 1;
}