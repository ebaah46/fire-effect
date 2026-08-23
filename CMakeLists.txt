cmake_minimum_required(VERSION 3.24)

project(FireEffect
    VERSION 1.0.0
    DESCRIPTION "Real-time demoscene fire effect — C++20 / Qt6 / QML"
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Export compile_commands.json for IDE code intelligence (clangd, etc.).
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(ENABLE_ASAN "Enable AddressSanitizer" OFF)
option(ENABLE_UBSAN "Enable UndefinedBehaviorSanitizer" OFF)

find_package(Qt6 REQUIRED COMPONENTS Core Gui Quick Qml)

qt_standard_project_setup()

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
    Qt6::Gui
    Qt6::Quick
    Qt6::Qml
)

qt_add_qml_module(fire_effect
    URI FireEffect
    VERSION 1.0
    RESOURCE_PREFIX "/qt/qml"
    NO_GENERATE_EXTRA_QMLDIRS
    QML_FILES
        qml/Main.qml
    )

qt_finalize_executable(fire_effect)

target_compile_options(fire_effect PRIVATE $<$<CONFIG:Release>:-Werror>)

if(ENABLE_ASAN)
    target_compile_options(fire_effect PRIVATE -fsanitize=address -fno-omit-frame-pointer)
    target_link_options(fire_effect PRIVATE -fsanitize=address)
endif()

if(ENABLE_UBSAN)
    target_compile_options(fire_effect PRIVATE -fsanitize=undefined)
    target_link_options(fire_effect PRIVATE -fsanitize=undefined)
endif()


option(BUILD_TESTING "Build tests" ON)

if(BUILD_TESTING)
    enable_testing()
    add_subdirectory(tests)
endif()