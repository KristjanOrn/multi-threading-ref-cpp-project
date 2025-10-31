#ifndef MESSAGE_TYPES_H
#define MESSAGE_TYPES_H

#include <string>

enum class MsgType {
    CAN_FRAME,
    MQTT_PACKET,
    SENSOR_DATA,
    CONFIG_UPDATE
};

struct Message {
    MsgType type;
    std::string payload;
};

#endif