cmake_minimum_required(VERSION 3.10)
project(music)
include_directories(inc)
set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
add_compile_options(-Wall)

option(SHOW_BUGS "" OFF)
if(SHOW_BUGS)
    add_definitions(-DSHOW_BUGS)
endif()

add_executable(${PROJECT_NAME}
    inc/music/resources.hpp
    src/main.cpp
    src/resources.cpp
)
