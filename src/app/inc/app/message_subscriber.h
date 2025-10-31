#ifndef MESSAGE_SUBSCRIBER_H
#define MESSAGE_SUBSCRIBER_H

// Straight from Chat GPS, review and rewrite needed

#include "message.h"
#include <queue>
#include <mutex>
#include <condition_variable>
#include <vector>
#include <map>
#include <memory>
#include <set>
#include <optional>

class Subscriber {
public:
    Subscriber() = default;

    void push(Message msg) {
        {
            std::lock_guard<std::mutex> lock(mtx);
            queue.push(std::move(msg));
        }
        cv.notify_one();
    }

    Message wait_and_pop() {
        std::unique_lock<std::mutex> lock(mtx);
        cv.wait(lock, [this]{ return !queue.empty(); });
        Message msg = std::move(queue.front());
        queue.pop();
        return msg;
    }

    std::optional<Message> try_pop() {
        std::lock_guard<std::mutex> lock(mtx);
        if (queue.empty()) return {};
        Message msg = std::move(queue.front());
        queue.pop();
        return msg;
    }

private:
    std::queue<Message> queue;
    std::mutex mtx;
    std::condition_variable cv;
};

#endif