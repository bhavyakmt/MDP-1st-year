cmake_minimum_required(VERSION 3.22)
project(MORPHX_Control LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
add_subdirectory("C:/raylib/raylib" raylib-build)

add_executable(morphx_gui
    morphx_raylib_gui.cpp
    serial_comm.cpp
)

target_link_libraries(morphx_gui PRIVATE raylib)
target_include_directories(morphx_gui PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})