cmake_minimum_required(VERSION 3.16)
project(auto_telemetry CXX)
set(CMAKE_CXX_STANDARD 17)

add_executable(auto_telemetry
    src/main.cpp
    src/telemetry.cpp
    src/safety_monitor.cpp
)
target_include_directories(auto_telemetry PRIVATE src)
