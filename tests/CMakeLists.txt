include(FetchContent)
FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
)

FetchContent_MakeAvailable(googletest)

add_library(FireModelLib STATIC ../src/model/fire_model.cpp)
target_include_directories(FireModelLib PUBLIC ../src/model)

add_executable(FireModelTests fire_model_tests.cpp)

target_link_libraries(FireModelTests PRIVATE gtest_main FireModelLib)

include(GoogleTest)
gtest_discover_tests(FireModelTests)

target_compile_options(FireModelLib PRIVATE $<$<CONFIG:Release>:-Werror>)
target_compile_options(FireModelTests PRIVATE $<$<CONFIG:Release>:-Werror>)
