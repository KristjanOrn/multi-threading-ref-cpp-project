// message_bus.h
#ifndef MESSAGE_BUS_H
#define MESSAGE_BUS_H


#include "app/message_subscriber.h"
#include "app/message_types.h"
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
    std::shared_ptr<Subscriber> subscribe(const std::set<MsgType>& types);
    void publish(ThreadID from, MsgType msg_type, const msg_payload_t& data);
    void publish(ThreadID from, MsgType msg_type);

private:
    std::mutex bus_mtx;
    std::map<MsgType, std::vector<std::shared_ptr<Subscriber>>> subscribers;
};

#endif