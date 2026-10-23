

# PROJECT SETUP =============================================================
cmake_minimum_required(VERSION 3.24)
project(zone_computation_test)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# INCLUDE LIBRARIES & EXECUTABLES
add_subdirectory(lib)
add_subdirectory(executable)
add_subdirectory(elaboration/in/prototyping)



