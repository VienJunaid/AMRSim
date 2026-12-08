# AMRSim

A simulation of autonomous mobile robots performing pickup and delivery
missions with multithreaded execution.

## Project Demo Video

https://youtu.be/gbClf7STqus

## Team

Nabil Mouss & Vien Tran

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

./build-AMRSim/amrsim
```

## Team member contributions

Nabil Mouss: Worked on the SFML portion, connecting the logic from the custom classes, and created the build of the project.

Vien Tran: Worked on the logic of the robots and the threading portion.

## Statement of Work

AMRSim simulates warehouse robots performing pickup and delivery jobs. It uses custom C++ classes and std::thread to calculate robot movement in parallel, then resolves overlaps and updates robot states serially. An SFML 2.6.2 interface shows the simulation and lets users pause, adjust speed, add robots, and change thread counts. Nabil built the interface, controls, timing, build setup, and documentation. Vien built the simulation logic, mission dispatcher, collision resolver, thread pool, and benchmarks. Performance is measured by comparing tick times across thread counts under the same conditions.

## Measureable results

- Robot count
- Thread count increase
- Tick time changes with more threads