cmake_minimum_required(VERSION 3.16)

project(LogGuard LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(logguard main.cpp)

add_subdirectory(exercises)