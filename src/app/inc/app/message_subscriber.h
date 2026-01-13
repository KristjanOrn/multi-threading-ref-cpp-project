#ifndef MESSAGE_SUBSCRIBER_H
#define MESSAGE_SUBSCRIBER_H

#include "app/message_types.h"
#include <mutex>
#include <condition_variable>
#include <vector>
#include <map>
#include <memory>
#include <set>
#include <optional>
#include <queue>

class Subscriber {
public:
    Subscriber() = default;

    void push(msg_bus_message msg);
    std::optional<msg_bus_message> wait_and_pop(std::stop_token st);
    std::optional<msg_bus_message> try_pop();

private:
    std::queue<msg_bus_message> queue;
    std::mutex mtx;
    std::condition_variable_any cv;
};

#endif