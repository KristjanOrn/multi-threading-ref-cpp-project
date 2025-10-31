#include "app/message_types.h"
#include "app/message_subscriber.h"
#include <queue>
#include <mutex>
#include <condition_variable>
#include <vector>
#include <map>
#include <memory>
#include <set>
#include <optional>


void Subscriber::push(msg_bus_message msg) {
    {
        std::lock_guard<std::mutex> lock(mtx);
        queue.push(std::move(msg));
    }
    cv.notify_one();
}

msg_bus_message Subscriber::wait_and_pop() {
    std::unique_lock<std::mutex> lock(mtx);
    cv.wait(lock, [this]{ return !queue.empty(); });
    msg_bus_message msg = std::move(queue.front());
    queue.pop();
    return msg;
}

std::optional<msg_bus_message> Subscriber::try_pop() {
    std::lock_guard<std::mutex> lock(mtx);
    if (queue.empty()) return {};
    msg_bus_message msg = std::move(queue.front());
    queue.pop();
    return msg;
}