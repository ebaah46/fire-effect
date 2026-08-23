# =============================================================================
# Fire Effect — Real-time demoscene fire effect
#
# Dependencies managed by Conan.  After running
#
#   conan install . -of build
#
# configure and build with the generated preset, or pass the toolchain
# directly:
#
#   cmake -S . -B build --preset conan-release
#   cmake --build --preset conan-release
#
# or equivalently:
#
#   cmake -S . -B build -G Ninja \
#       -DCMAKE_TOOLCHAIN_FILE=build/generators/conan_toolchain.cmake
#   cmake --build build
#
# Architecture (MVC)
#   Model       src/model/      Pure C++ math — zero Qt dependencies.
#   View        Main.qml        QML scene rendering the fire texture.
#   Controller  src/controller/ QQuickItem subclass bridging Model -> View.
#
# See CLAUDE.md for full architecture docs.
# =============================================================================

cmake_minimum_required(VERSION 3.24)

# ---------------------------------------------------------------------------
# 1.  Project
# ---------------------------------------------------------------------------
project(FireEffect
    VERSION 1.0.0
    DESCRIPTION "Real-time demoscene fire effect — C++20 / Qt6 / QML"
    LANGUAGES CXX
)

# ---------------------------------------------------------------------------
# 2.  C++ standard
# ---------------------------------------------------------------------------
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Export compile_commands.json for IDE code intelligence (clangd, etc.).
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# ---------------------------------------------------------------------------
# 3.  Find Qt6
#     Qt6::Core  — application event loop, image buffer
#     Qt6::Gui   — QImage pixel buffer the controller draws into
#     Qt6::Quick — QQuickItem subclass for scene-graph integration
#     Qt6::OpenGL — required when Qt is built as static libraries
#                   (Conan default): Qt6::Quick references QOpenGL symbols
#                   directly.  Can be dropped with shared Qt builds.
# ---------------------------------------------------------------------------
find_package(Qt6 REQUIRED COMPONENTS Core Gui Quick Qml OpenGL)

# Qt 6.5+ project convention: enables AUTOMOC/AUTORCC/AUTOUIC etc.
qt_standard_project_setup()

# ---------------------------------------------------------------------------
# 4.  Model + Controller + application entry point
#     Model and controller are kept in separate source directories (src/model/
#     and src/controller/) to enforce MVC boundaries by convention rather than
#     by an extra library target.
# ---------------------------------------------------------------------------
qt_add_executable(fire_effect MANUAL_FINALIZATION
    src/main.cpp
    src/model/fire_model.cpp
    src/controller/fire_controller.cpp
)

target_include_directories(fire_effect PRIVATE
    src/model
    src/controller
)

target_link_libraries(fire_effect PRIVATE
    Qt6::Core
    Qt6::Gui             # QImage buffer
    Qt6::Quick           # QQuickItem subclass
    Qt6::Qml             # QML support
    Qt6::OpenGL          # QOpenGLPaintDevice, QOpenGLFramebufferObject
)

# ---------------------------------------------------------------------------
# 6.  QML View — declarative scene graph rendering
# ---------------------------------------------------------------------------
qt_add_qml_module(fire_effect
    URI FireEffect
    VERSION 1.0
    RESOURCE_PREFIX "/qt/qml"
    NO_GENERATE_EXTRA_QMLDIRS
    QML_FILES
        qml/Main.qml
    )

# Required after qt_standard_project_setup() with MANUAL_FINALIZATION.
# Finalises resource registration, QML type information, etc.
# (qt_add_qml_module defers into this one call, avoiding a double-finalize.)
qt_finalize_executable(fire_effect)

# ---------------------------------------------------------------------------
# 7.  Compiler diagnostics — treat warnings as errors in Release
# ---------------------------------------------------------------------------
add_compile_options($<$<CONFIG:Release>:-Werror>)
