# fire-effect

Real-time demoscene fire effect — C++20 / Qt6 / QML.

## Prerequisites

- [Conan](https://conan.io/) ≥ 2
- [CMake](https://cmake.org/) ≥ 3.24
- [Clang](https://clang.llvm.org/) You can use any compiler of your choice. Remember to set `CC` and `CXX` environment variables.
- [Ninja](https://ninja-build.org/)

## Build

Ensure your Conan profile is set up first. See the [Conan docs](https://docs.conan.io/en/latest/getting_started.html#creating-a-profile) if you haven't done this yet.

```sh
# 1. Install Qt6 dependencies via Conan
conan install . --output-folder build --build=missing

# 2. Configure with CMake
cmake -S . -B build -G Ninja \
    -DCMAKE_TOOLCHAIN_FILE=build/generators/conan_toolchain.cmake -DCMAKE_BUILD_TYPE=Release

# 3. Build
cmake --build build
```

The build generates `build/compile_commands.json` for IDE code intelligence (clangd, etc.).

## Architecture

```
src/
├── main.cpp                 Application entry point
├── model/
│   ├── fire_model.hpp/cpp   Pure C++ math — no Qt dependencies
│   └── fire_palette.hpp     Heat-indexed RGBA color lookup table
└── controller/
    └── fire_controller.hpp/cpp   QQuickItem subclass bridging Model → View

qml/
└── Main.qml                 QML scene rendering the fire texture
```
