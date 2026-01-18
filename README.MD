# C++ multi threading referance project

## Environment setup
Install the required tools to build the application

    sudo apt install git build-essential cmake ninja-build can-utils -y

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

## Setup hardware can controller

Start by enabling the spi interface on the pi. To open raspy-config run

    sudo raspi-config

enter interface options, select spi and then enable spi. To setup the CAN interface you need ot edit the boot config

    sudo nano /boot/firmware/config.txt

Att the botom of the file add the following.

    dtparam=spi=on
    dtoverlay=mcp2515,spi0-0,interrupt=25,clock=16000000
    dtoverlay=spi0-hw-cs

> **Note:** The clock should be set to the clock frequency of the MCP2515. There are only 2 frequency, 8MHz and 16Mhz. The above configuration expects a clock speed of 16MHz.

Now reboot the pi

    sudo reboot

Finally enable the can interface by running 

    sudo ip link set can0 up type can bitrate 500000

Check if the setup was successful by running ifconfig. You should se a can0 device listed.


## Setup Savvy CAN MQTT stream

Install Mosquitto MQTT broker

    sudo apt install mosquitto mosquitto-clients -y

We need to change Mosquitto configuration to allow external devices to connect to the broker. Edit the configuration file

    sudo nano /etc/mosquitto/conf.d/default.conf

The above command creates a new config file. Add the following to the file.

    listener 1883 0.0.0.0
    allow_anonymous true

Restart Mosquitto

    sudo systemctl restart mosquitto


Clone pymqtt2can repository. It is a python script that publishes all received CAN bus messages from a can port to a mqtt topic. This allows SavvyCAN to view and log can bus messages remotely on any PC connected to the same network as the raspberry pi.

    git clone https://github.com/collin80/pymqtt2can.git

To run pymqtt2can you need to setup a virtual environment and install the required packages

    python -m venv env
    source env/bin/activate
    pip install python-can paho-mqtt

### setup startup services to run the applications on boot. 

To create a service that starts the can interface 

    sudo nano /etc/systemd/system/can0.service

and paste the following in to the new file.  

    [Unit]
    Description=CAN interface setup
    After=network.target

    [Service]
    Type=oneshot
    ExecStart=/sbin/ip link set can0 type can bitrate 500000
    ExecStart=/sbin/ifconfig can0 up
    RemainAfterExit=yes

    [Install]
    WantedBy=multi-user.target

To create a service that starts the mqtt 2 can bridge 

    sudo nano /etc/systemd/system/mqtt2can.service

and paste the following in to the new file. 

    [Unit]
    Description=Starts mqtt 2 can bridge
    After=can0.service mosquitto.service network-online.target
    Requires=can0.service mosquitto.service
    Wants=network-online.target

    [Service]
    Type=simple
    User=teamspark
    WorkingDirectory=/home/teamspark/pymqtt2can
    ExecStart=/home/teamspark/pymqtt2can/env/bin/python /home/teamspark/pymqtt2can/PyMQTT2CAN.py -u null -p null -i can0 -t>
    Restart=always
    StandardOutput=inherit
    StandardError=inherit

    [Install]
    WantedBy=multi-user.target

Now reload the demon 

    sudo systemctl daemon-reload
    sudo systemctl enable can0.service
    sudo systemctl start can0.service
    sudo systemctl enable mqtt2can.service
    sudo systemctl start mqtt2can.service
