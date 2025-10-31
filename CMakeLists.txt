cmake_minimum_required(VERSION 3.31)

# Name project
SET(ProjectName telemetry-logger)

project(${ProjectName})

# Find Paho MQTT (installed globally)
find_package(PahoMqttCpp REQUIRED)

add_executable(${ProjectName})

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