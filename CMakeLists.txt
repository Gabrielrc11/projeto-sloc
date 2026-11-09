cmake_minimum_required(VERSION 3.31..4.4)
project(SlocProject VERSION 1.0.0 LANGUAGES CXX)

# CMAKE_EXPORT_COMPILE_COMMANDS.
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# === SETTING VARIABLES ===
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra -Wfatal-errors -pedantic")

# C++17, no compiler extensions.
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_STANDARD_REQUIRED YES)

# Include directories
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/include)
# TODO: figure out tcolor.h ... maybe.

# === Libraries ===
# RunningOptions
add_library(options src/options.cpp include/options.hpp src/manage_files.cpp)

# States for parser class
add_library(states src/states.cpp src/strings.cpp src/comments.cpp include/states.h)

# Parser class
add_library(parser src/parser.cpp include/parser.h)
target_link_libraries(parser PRIVATE states)

# === Main App ===
add_executable(sloc src/main.cpp)
target_link_libraries(sloc PRIVATE options parser)
