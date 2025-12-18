cmake_minimum_required(VERSION 3.20)
project(MazePathFinder LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ---------------------------------------
# Create shared MazeCore library
# ---------------------------------------
add_library(MazeCore
    Maze.cpp
    Maze.h
)

target_include_directories(MazeCore PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

# ---------------------------------------
# Terminal executable
# ---------------------------------------
add_executable(MazeTerminal
    main_terminal.cpp
)

target_link_libraries(MazeTerminal PRIVATE MazeCore)

if (MSVC)
    target_compile_options(MazeTerminal PRIVATE /W4 /permissive-)
endif()

# ---------------------------------------
# Raylib executable
# ---------------------------------------
find_package(raylib CONFIG REQUIRED)

add_executable(MazeRaylib
    main_raylib.cpp
)

target_link_libraries(MazeRaylib PRIVATE MazeCore raylib)

if (MSVC)
    target_link_libraries(MazeRaylib PRIVATE winmm gdi32 opengl32)
    target_compile_options(MazeRaylib PRIVATE /W4 /permissive-)
endif()
