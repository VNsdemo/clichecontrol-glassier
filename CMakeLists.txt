cmake_minimum_required(VERSION 3.28)

project(ClicheControl VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Glassier is consumed as a pinned Git submodule. Its project builds its
# reusable libraries when included from another CMake project.
add_subdirectory(external/Glassier)

# Our application is kept outside the upstream framework.
add_subdirectory(Apps/ClicheControl)
