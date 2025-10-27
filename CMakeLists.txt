cmake_minimum_required(VERSION 3.31)

project(telemetry-logger)

add_executable(telemetry-logger)

target_sources(telemetry-logger
  PRIVATE 
    src/main.cpp
)
