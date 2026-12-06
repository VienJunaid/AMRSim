# AMRSim

# What OS was used and any third-party libraries along with links:

...

# Steps to compile

### To build: 
```cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DAMRSIM_BUILD_GUI=ON -DCMAKE_PREFIX_PATH="$(brew --prefix sfml@2)"```

### To compile the files:

```cmake --build build -j```

