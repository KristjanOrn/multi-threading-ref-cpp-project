cmake_minimum_required(VERSION 3.28)

# Name project
SET(ProjectName telemetry-logger)

project(${ProjectName})

# Find Paho MQTT (installed globally)
find_package(PahoMqttCpp REQUIRED)

add_executable(${ProjectName})

# Require C++20 for this target
target_compile_features(${ProjectName} PRIVATE cxx_std_20)

# Enforce it (no fallback)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

target_sources(${ProjectName}
  PRIVATE
    src/main.cpp 
    #src/mqtt-test.cpp
    #src/can-test.cpp
)

# Link to both Paho MQTT C++ and C libraries
target_link_libraries(${ProjectName}
    PRIVATE
        PahoMqttCpp::paho-mqttpp3
        paho-mqtt3as
)

add_subdirectory(src/can_bus_thread)
add_subdirectory(src/app)
