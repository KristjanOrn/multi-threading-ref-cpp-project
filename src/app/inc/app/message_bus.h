// message_bus.h
#ifndef MESSAGE_BUS_H
#define MESSAGE_BUS_H

// Straight from Chat GPT, review and rewrite needed

#include "message.h"
#include <queue>
#include <mutex>
#include <condition_variable>
#include <vector>
#include <map>
#include <memory>
#include <set>
#include <optional>


// message_bus.h (continued)
class MessageBus {
public:
    // Subscribe to a set of message types
    std::shared_ptr<Subscriber> subscribe(const std::set<MsgType>& types) {
        auto sub = std::make_shared<Subscriber>();
        std::lock_guard<std::mutex> lock(bus_mtx);
        for (auto t : types) {
            subscribers[t].push_back(sub);
        }
        return sub;
    }

    // Publish a message to all subscribers of its type
    void publish(const Message& msg) {
        std::lock_guard<std::mutex> lock(bus_mtx);
        auto it = subscribers.find(msg.type);
        if (it != subscribers.end()) {
            for (auto& sub : it->second) {
                sub->push(msg);
            }
        }
    }

private:
    std::mutex bus_mtx;
    std::map<MsgType, std::vector<std::shared_ptr<Subscriber>>> subscribers;
};

#endif