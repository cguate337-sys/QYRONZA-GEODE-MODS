cmake_minimum_required(VERSION 3.21)
project(QYRONZA_CLICK VERSION 0.1.0)

find_package(Geode REQUIRED)

add_library(${PROJECT_NAME} SHARED
    src/main.cpp
)

setup_geode_mod(${PROJECT_NAME})
