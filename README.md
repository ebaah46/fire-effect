# fire-effect

Real-time demoscene fire effect using C++20 and Qt6 / QML.

## Target Platform

- **OS:** Linux (x86_64)
- **Compiler:** Clang with libc++
- **Build System:** CMake + Ninja
- **Package Manager:** Conan 2

## Prerequisites

- [Conan](https://conan.io/) ≥ 2
- [CMake](https://cmake.org/) ≥ 3.24
- [Clang](https://clang.llvm.org/) — you can use any compiler of your choice.
  Set `CC` and `CXX` environment variables beforehand if it isn't your system default.
- [Ninja](https://ninja-build.org/)

## System Dependencies (Linux)

Qt6 requires a number of system libraries that are **not** bundled in the Conan
package. Install them with your distro's package manager **before** building.

### Debian / Ubuntu / Linux Mint

```sh
sudo apt update && sudo apt install -y xorg-dev \
    libxcb-util-dev \
    build-essential
```

## Conan Profile

Ensure you have a default Conan profile. If not, create one:

```sh
conan profile detect
```

```ini
[settings]
os=Linux
arch=x86_64
compiler=<clang or your compiler>
compiler.version=<your-clang-version or your compiler version>
compiler.libcxx=libc++
build_type=Release
```

> **Note:** The project sets `compiler.cppstd=20` in `conanfile.py`, so the
> profile does not need to specify it explicitly.

## Build

If you encounter any issues with missing system packages when you run the conan command below, you can manually install them via your distro's package manager. Or set the `tools.system.package_manager` option to `install` in your Conan profile.

```sh
# 1. Install Qt6 and GTest dependencies via Conan
conan install . --output-folder build --build=missing

# 2. Configure with CMake
cmake -S . -B build -G Ninja \
    -DCMAKE_TOOLCHAIN_FILE=build/generators/conan_toolchain.cmake -DCMAKE_BUILD_TYPE=Release

# 3. Build
cmake --build build
```
You may add the cmake flag -DBUILD_TESTING=ON to build tests and -DBUILD_TESTING=OFF to skip building tests.
The build generates `build/compile_commands.json` for IDE code intelligence
(clangd, etc.).

<<<<<<< HEAD
The build generates `build/compile_commands.json` for IDE code intelligence
(clangd, etc.).

> **Note on CMake configure output:** The Conan recipe in `conanfile.py`
> activates only the Qt modules the fire effect needs (`qtdeclarative`,
> `qtshadertools`) and trims the rest. You will see informational messages
> like `"Conan: Component target declared 'Qt6::Widgets'"` and warnings
=======
> **Note on CMake configure output:** The Conan recipe in `conanfile.py`
> activates only the Qt modules the fire effect needs (`qtdeclarative`,
> `qtshadertools`) and trims the rest. You will see informational messages
> like `"Conan: Component target declared 'Qt6::Widgets'"` and messages
> about QML plugin link targets (e.g. `qtquickcontrols2plugin`) that do
> not exist in the current scope. These are expected — the missing targets
> are dynamic plugins that the QML engine loads at runtime, and the project
> explicitly disables the static import scan via
> `QT_QML_MODULE_NO_IMPORT_SCAN` used in the `CMakeLists.txt`.

## Running

The Conan install step generates a runtime environment script that sets
`QT_PLUGIN_PATH`, library paths, and other environment variables that the
application needs. Source it before launching:

```sh
source build/generators/conanrun.sh
./build/fire_effect
```

If you are running under **Wayland** and the application fails to start, set:

```sh
QT_QPA_PLATFORM=wayland ./build/fire_effect
```

The `qtwayland` Conan module must be available for this to work.

You can also run the tests by running `ctest` in the `build` directory.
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
