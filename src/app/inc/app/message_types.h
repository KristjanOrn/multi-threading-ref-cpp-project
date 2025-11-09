#ifndef MESSAGE_TYPES_H
#define MESSAGE_TYPES_H

#include <string>
#include <variant>
#include <cstdint>

enum class MsgType {
    CAN_FRAME,
    CONFIG_UPDATE
};

enum class ThreadID{
    MAIN_THREAD,
    CAN_BUS_THREAD
};

// ====Message bus data types====

struct msg_data_can_fraim{
    uint64_t timestamp; // unix timestamp in milli seconds
    uint8_t can_id;
    uint8_t dlc;
    char data[8];
};

struct msg_data_config_update{
    uint8_t conf_id;
    uint32_t conf_val;
};
//==============================

// msg bus data types must be added to this list
using msg_payload_t = std::variant<
    std::monostate,
    msg_data_can_fraim,
    msg_data_config_update
>;

struct msg_bus_message {
    ThreadID from;
    MsgType type;
    msg_payload_t data;
};



#endif