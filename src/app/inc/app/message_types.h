#ifndef MESSAGE_TYPES_H
#define MESSAGE_TYPES_H

#include <string>

enum class MsgType {
    CAN_FRAME
};

enum class ThreadID{
    MAIN_THREAD,
    CAN_BUS_THREAD
};

struct msg_data_can_fraim{
    uint timestamp; // unix timestamp in milli seconds
    uint can_id;
    uint dlc;
    char data[8];
};

struct msg_bus_message {
    MsgType type;
    std::string data;
};



#endif