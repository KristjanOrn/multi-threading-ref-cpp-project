cmake_minimum_required(VERSION 3.31)

project(telemetry-logger)

# Find Paho MQTT (installed globally)
find_package(PahoMqttCpp REQUIRED)

add_executable(telemetry-logger)

target_sources(telemetry-logger
  PRIVATE
    src/main.cpp 
    #src/mqtt-test.cpp
    #src/can-test.cpp
)

# Link to both Paho MQTT C++ and C libraries
target_link_libraries(telemetry-logger
    PRIVATE
        PahoMqttCpp::paho-mqttpp3
        paho-mqtt3as
)