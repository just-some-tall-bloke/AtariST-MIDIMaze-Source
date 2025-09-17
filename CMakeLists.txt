cmake_minimum_required(VERSION 3.10)
project(MIDIMaze_CPP)

set(CMAKE_CXX_STANDARD 17)

add_executable(midimaze
    cpp_src/main.cpp
    cpp_src/Player.cpp
    cpp_src/Maze.cpp
    cpp_src/Game.cpp
    cpp_src/Renderer.cpp
    cpp_src/Stubs.cpp
    cpp_src/Globals.cpp
)
