cmake_minimum_required(VERSION 3.16)

project(puzzle8 CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(raylib REQUIRED)

find_library(RAYLIB_LIB NAMES raylib REQUIRED)
find_path(RAYLIB_INCLUDE_DIR NAMES raylib.h REQUIRED)

file(GLOB SRC src/*.cpp)

add_executable(puzzle8 ${SRC})

target_include_directories(puzzle8 PRIVATE ${RAYLIB_INCLUDE_DIR})
target_link_libraries(puzzle8 PRIVATE ${RAYLIB_LIB})

if(APPLE)
    target_link_libraries(puzzle8 PRIVATE
        "-framework IOKit"
        "-framework Cocoa"
        "-framework OpenGL"
        "-framework CoreVideo"
        "-framework CoreAudio"
        "-framework AudioToolbox"
    )
endif()

if(WIN32)
    target_link_libraries(puzzle8 PRIVATE
        winmm
        gdi32
        opengl32
        user32
        shell32
    )
endif()