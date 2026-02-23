cmake_minimum_required(VERSION 3.28)
project(McpServerCpp LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Link with external dependencies
add_subdirectory(libs/external)

# Enable CTest test discovery and add tests subdirectory
add_subdirectory(src)
add_subdirectory(tests)
