# Project: Fire Effect 

## Project Overview
This is a real-time implementation of the classic demoscene fire effect. Built for entertainment and learning purposes and deliberately used as a showcase of solid C++ engineering practices so how the code is written is important as much as the effect itself.

The math is handled in pure C++ (optimized for CPU cache and SIMD auto-vectorization), and rendering is handled by pushing a pre-allocated `QImage` directly to the Qt Quick Scene Graph GPU texture pipeline. 

## Tech Stack
- **Language:** C++20
- **Framework:** Qt6 (Core, Gui, Quick)
- **UI:** QML
- **Build System:** CMake with Ninja
- **Package Manager:** Conan

## Platform
- **OS:** Windows
- **Architecture:** x86_64
- **Compiler:** Clang

## Architecture & Core Rules
Strict separation of concerns MUST be maintained according to the MVC pattern:
1. **Model:** Pure C++ math. No Qt dependencies. Manages the heat grid, intensity, decay, and simulation logic. 
2. **View:** Preferably a qml file that declares the basic UI required here, it should receive the fire data from the controller layer to render the image in real-time.
3. **Controller:** Possibly a `QQuickItem` subclass that reads from the `Model`, writes to a `QImage` in the `View`.
