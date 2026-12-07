
cmake_minimum_required(VERSION 3.16)

project(LogGuard LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)


add_library(parser parser.cpp)
target_include_directories(parser PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

add_executable(logguard main.cpp)
target_link_libraries(logguard PRIVATE parser)

add_subdirectory(exercises)

enable_testing()
add_subdirectory(tests)


