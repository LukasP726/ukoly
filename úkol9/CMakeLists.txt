cmake_minimum_required(VERSION 3.27)  # novější verze CMake podporuje moduly
project(FilesystemUtils LANGUAGES CXX)

set(CMAKE_CXX_COMPILER "clang++")
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
add_executable(main main.cpp filesystem_utils.ixx filesystem_utils.cpp)