# C++ multi threading referance project

## Environment setup
Install the required tools to build the application

    sudo apt install build-essential
    sudo apt install cmake
    sudo apt install ninja-build
    sudo apt install can-tools

Install paho mqtt. Start by fetching all submodules

    git submodule update --init --recursive

cd in to the paho mqtt directory

    cd libs/paho.mqtt.cpp

No build and install mqtt

    cmake -Bbuild -H. -DPAHO_WITH_MQTT_C=ON -DPAHO_BUILD_EXAMPLES=ON
    sudo cmake --build build/ --target install

To build the application run the following from the project root

    cmake . -B build
    cmake --build build

To run the application after building

    ./build/telemetry-logger vcan0

## Setup a virtual can port for testing with out can hardware

    sudo modprobe vcan
    sudo ip link add dev vcan0 type vcan
    sudo ip link set up vcan0

## Running with virtual CAN bus data

It is posible to send can packages to both the virtual and real can ports. Using can-utils you can send a single can packet with the command

    cansend <can-port> <can_id>#<can data in hex>

for example 
    
    cansend vcan0 123#1122334455667788

It is also possible to send a recorded log of CAN messages to the socket the canplayer command. To play a recording to the virtual can socket use the following command.

    canplayer -I utils/output/gps_AIH.log vcan0=can0


