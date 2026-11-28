cmake_minimum_required(VERSION 3.20)
project(ray LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_executable(${PROJECT_NAME} ppm.cpp)

if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU") 
    target_link_libraries(${PROJECT_NAME} PRIVATE stdc++exp)
endif()