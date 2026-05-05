cmake_minimum_required(VERSION 3.16)

project(PUT_Solar_Dynamics_Dashboard VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Opcje projektu
option(BUILD_TESTS "Build unit tests" OFF)
option(ENABLE_CANBUS "Enable CAN bus communication" ON)

# Subdirectories
add_subdirectory(GUI)

# Informacje o projekcie
message(STATUS "===========================================")
message(STATUS "PUT Solar Dynamics - Car Dashboard")
message(STATUS "Version: ${PROJECT_VERSION}")
message(STATUS "CAN Bus: ${ENABLE_CANBUS}")
message(STATUS "===========================================")
