cmake_minimum_required(VERSION 3.10.0)
project(imu VERSION 0.1.0 LANGUAGES C CXX)

add_executable(imu 
    source/Types.hpp
    source/InertiaMeasurementUnit.hpp
    source/InertiaMeasurementUnit.cpp
    source/main.cpp)

target_link_libraries(
    imu

    PRIVATE wiringPi # Will find if WiringPi is properly installed
)