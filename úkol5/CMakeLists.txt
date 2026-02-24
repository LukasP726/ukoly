cmake_minimum_required(VERSION 4.0)
project(05)

set(CMAKE_CXX_STANDARD 23)

include_directories(.)

add_executable(05
        DataLoader.cpp
        DataLoader.h
        Drawing.cpp
        Drawing.h
        main.cpp)
