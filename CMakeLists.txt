cmake_minimum_required(VERSION 3.16)

project(LogGuard LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(parser src/parser.cpp)
target_include_directories(parser PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

add_library(analyzer src/analyzer.cpp)
target_link_libraries(analyzer PUBLIC parser)
target_include_directories(analyzer PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)


add_library(cli src/cli.cpp)
target_link_libraries(cli PRIVATE analyzer)
target_include_directories(cli PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

add_executable(logguard src/main.cpp)
target_link_libraries(logguard PRIVATE cli)

add_subdirectory(exercises)

enable_testing()
add_subdirectory(tests)


