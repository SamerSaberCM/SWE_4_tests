cmake_minimum_required(VERSION 3.16)
project(vehicle_platform CXX)
set(CMAKE_CXX_STANDARD 17)

add_executable(vehicle_platform
    main.cpp
    components/battery_management/lib/fixed_point.cpp
    components/battery_management/src/battery_monitor.cpp
    components/battery_management/src/charge_controller.cpp
    components/climate_control/lib/pid.cpp
    components/climate_control/src/cabin_climate.cpp
    components/lighting_control/lib/debounce.cpp
    components/lighting_control/src/light_controller.cpp
)
