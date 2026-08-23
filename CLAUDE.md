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
- **OS:** Linux
- **Architecture:** x86_64
- **Compiler:** Clang

## Architecture & Core Rules
Strict separation of concerns MUST be maintained according to the MVC pattern:
1. **Model:** Pure C++ math. No Qt dependencies. Manages the heat grid, intensity, decay, and simulation logic. 
2. **View:** Preferably a qml file that declares the basic UI required here, it should receive the fire data from the controller layer to render the image in real-time.
3. **Controller:** Possibly a `QQuickItem` subclass that reads from the `Model`, writes to a `QImage` in the `View`.

## Code Style & Rules

### C++ Style
- Use modern C++20 features where necessary.
- **Naming Conventions:** 
  - Classes/Structs: `PascalCase` (e.g., `FireController`, `FireModel`)
  - Variables/Members: `camelCase` (e.g., `m_lastUpdateTime`)
  - Functions/Methods: `camelCase` (e.g., `setIntensity`)
  - Constants/Macros: `UPPER_SNAKE_CASE` (e.g., `FIRE_WIDTH`)
- Use `inline` for small, frequently called functions (like PRNG or array accessors) to ensure inlining.
- Always use RAII for dynamic resource management, for instance prefer `std::vector` over manually allocated dynamic C-style arrays (`new int[N]`).
- Do not leave commented-out code or dead code in the final output.

### QML Style
- Use modern Qt6 QML syntax (`import QtQuick`).
- Keep QML strictly declarative. Do not write imperative JavaScript blocks unless absolutely necessary for UI state transitions.
- Group properties logically (id first, then geometry, then visual properties, then custom properties).

## Self-Review Protocol (Before finishing a task)
Before presenting the final code to the user, you MUST internally review your generated code against this checklist. If any answer is "No", you must fix the code before outputting it.

1. **MVC Verification:** Does Model include any Qt headers? 
   - *If yes, remove them. The Model must be pure C++.*
2. **Math Verification:** Does Controller contain any fire algorithm logic?
   - *If yes, move that logic to Model.*
3. **Clean Output:** Are there commented-out blocks of code or TODOs left in the files?
   - *If yes, remove them. Provide only the final, clean implementation.*
4. **Build Verification:** Can the code be built successfully?
   - *If no, fix the build issues before outputting the code.*
