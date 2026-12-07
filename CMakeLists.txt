# Author: Nabil Mouss
# Date: 12/6/26
# GT username: nmouss3

cmake_minimum_required(VERSION 3.16)
project(AMRSim LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(Threads REQUIRED)

# Simulation code shared by the GUI, benchmark, and tests.
# No SFML dependency.
add_library(amrsim_core
    src/core/Config.cpp
    src/sim/Map.cpp
    src/sim/Mission.cpp
    src/sim/MissionDispatcher.cpp
    src/sim/Robot.cpp
    src/sim/CollisionResolver.cpp
    src/sim/World.cpp
    src/threading/ThreadPool.cpp
    src/bench/Benchmark.cpp
)

target_include_directories(amrsim_core PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/src"
)

target_link_libraries(amrsim_core PUBLIC Threads::Threads)

# Headless benchmark.
# add_executable(amrsim_bench src/bench_main.cpp)
# target_link_libraries(amrsim_bench PRIVATE amrsim_core)

add_test(NAME amrsim_tests COMMAND amrsim_tests)

# GUI: enable once the app/render files are implemented.

if(AMRSIM_BUILD_GUI)
    find_package(SFML 2.6.2 EXACT COMPONENTS graphics window system REQUIRED)

    add_executable(amrsim
        src/main.cpp
        src/render/window.cpp
        src/render/step.cpp;
        # add moire executables here...
    )

    target_link_libraries(amrsim PRIVATE
        amrsim_core
        sfml-graphics
        sfml-window
        sfml-system
    )

    # I dont think we need this Junaid...
    # add_custom_command(TARGET amrsim POST_BUILD
    #     COMMAND ${CMAKE_COMMAND} -E copy_directory
    #         "${CMAKE_CURRENT_SOURCE_DIR}/assets"
    #         "$<TARGET_FILE_DIR:amrsim>/assets"
    # )

endif()