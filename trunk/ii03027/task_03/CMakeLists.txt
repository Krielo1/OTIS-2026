cmake_minimum_required(VERSION 3.14)
project(PID_Simulation VERSION 1.0)

set(CMAKE_CXX_STANDARD 17)

include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

add_executable(pid_app src/main.cpp src/pid.cpp src/plant.cpp)

enable_testing()
add_executable(pid_tests test/test_pid.cpp src/pid.cpp)
target_link_libraries(pid_tests PRIVATE GTest::gtest GTest::gtest_main)

add_test(NAME PID_Tests COMMAND pid_tests)