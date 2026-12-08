# AMRSim

A simulation of autonomous mobile robots performing pickup and delivery
missions with multithreaded execution.

## Team

Nabil Mouss & Vien Tran

## Project Demo Video

https://youtu.be/gbClf7STqus

## Statement of Work

AMRSim simulates warehouse robots performing pickup and delivery jobs. It uses custom C++ classes and std::thread to calculate robot movement in parallel, then resolves overlaps and updates robot states serially. An SFML 2.6.2 interface shows the simulation and lets users pause, adjust speed, add robots, and change thread counts. Nabil built the interface, controls, timing, build setup, and documentation. Vien built the simulation logic, mission dispatcher, collision resolver, thread pool, and benchmarks. Performance is measured by comparing tick times across thread counts under the same conditions.

## What OS was used and any third-party libraries along with links:

- Project builds on PaceICE
- Both team members developed on macOS
- SFML 2.6.2 (https://www.sfml-dev.org/download/sfml/2.6.2/)

## Build and Run on PACE-ICE

Run these commands from the project root in a graphical desktop session.

### Load Conda

```sh
module load anaconda3/2023.03
source "$(conda info --base)/etc/profile.d/conda.sh"
```
### Create the Environment (First Time Only)

```sh
conda env create -f env/environment.yml
```

### Activate, Build, and Run

```sh
conda activate ece4122-6122

cmake -S . -B build-AMRSim \
  -DCMAKE_BUILD_TYPE=Release \
  -DAMRSIM_BUILD_GUI=ON \
  -DCMAKE_PREFIX_PATH="$CONDA_PREFIX"

cmake --build build-AMRSim -j

./build-AMRSim/amrsim # for SFML window.

or 

./build-AMRSim/amrsim --test  # for seeing different thread speeds.
```

## Report

The project is split up into two separate parts.

Vien Tran: who took care of the robot logic, thread creation, world creation, and the map.  
Nabil Mouss: who took care of connecting logic, SFML, environment compilation, and main loop.  

### Purpose: 

AMRSim is a simulation where robots perform pickup, delivery jobs, and avoid collisions. 

The simulation makes use of custom classes which are used to calculate robots positions, collision avoidance, map creation, and much more. Threading and SFML were used to show the speed up given more threads for calculating robot positions and SFML was used to actually show the robots interacting in the world given their positions, trajectory, and task at hand.

#### Custom classes

- World: This class owns the simulation and coordinates each update. This class is also what is provides simulation data to the SFML renderer..
- Robot: This class stores a robots position, mission, state, and movement logic.
- Map: This class stores floor dimensions, checks boundaries, and generates random positions.
- MissionDispatcher: Generates jobs, assigns them to idle robots, and tracks completion.
- CollisionResolver: Adjusts overlapping proposed robot positions.
- ThreadPool: Manages worker threads that calculate the robot movement in parallel.

#### Important structs:
- SimConfig: Hold simulation settings
- Vec2: Holds x, y coordinates and vector operations
- Mission: Pickup and delivery job data
- RobotIntent: Holds the proposed movement for 1 robot
- WorldStats: Has simulation counters and timings

### Results

| Threads | First run (ms) | Second run (ms) | Average (ms) | Speedup |
|---:|---:|---:|---:|---:|
| 1 | 1.17 | 1.08 | 1.13 | 1.00 |
| 2 | 0.60 | 0.57 | 0.58 | 1.93 |
| 4 | 0.34 | 0.30 | 0.32 | 3.51 |
| 8 | 0.27 | 0.25 | 0.26 | 4.33 |

With the results above we are about to see that the time of World::step() decreases given the number of threads created however scaling is not linear. Each movement covered one tick and used successive states of the simulation.
