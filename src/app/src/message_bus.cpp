#include "app/message_types.h"
#include "app/message_bus.h"
#include "app/message_subscriber.h"
#include <queue>
#include <mutex>
#include <condition_variable>
#include <vector>
#include <map>
#include <memory>
#include <set>
#include <optional>
#include <iostream>

/**
 * @brief Subscribes a new listener to one or more message types on the message bus.
 *
 * This function creates a shared Subscriber instance that listens for
 * messages of the specified types. The subscriber is registered internally
 * to the message bus, and a shared pointer to it is returned to the caller.
 *
 * Ownership of the subscriber is shared between:
 * - The message bus (one reference per subscribed message type)
 * - The caller that receives the returned shared pointer
 *
 * The Subscriber object remains valid as long as at least one shared
 * pointer (either in the message bus or held by the caller) still exists.
 * Once all references are released, the subscriber is automatically destroyed.
 *
 * @param types A set of MsgType values representing the message types
 *              that the new subscriber should listen to.
 *
 * @return std::shared_ptr<Subscriber>
 *         A shared pointer to the newly created Subscriber instance.
 *         The caller can use this object to receive messages or to signal
 *         when it no longer wishes to receive updates.
 *
 * @note Each message type in @p types adds one internal reference in the
 *       message bus. Therefore, the initial reference count for the subscriber
 *       will be @c types.size() + 1 after subscription.
 */
std::shared_ptr<Subscriber> MessageBus::subscribe(const std::set<MsgType>& types) {
    auto sub = std::make_shared<Subscriber>(); // create a subscriber object on the heep
    std::lock_guard<std::mutex> lock(bus_mtx);
    for (auto t : types) {
        subscribers[t].push_back(sub); // Asosiate the subscriber with each subscribed messsage type
    }
    return sub; // return a pointer to the subscriber object on the heep
}


/**
 * @brief Publishes a message with payload to all subscribers of the given type.
 *
 * This function delivers the provided msg_bus_message to every Subscriber
 * that has subscribed to the same message type. Each subscriber receives
 * a copy of the message via its internal queue, allowing multiple independent
 * consumers to process the same data.
 *
 * This function is thread-safe. It acquires a lock on the internal message bus
 * mutex to prevent concurrent modifications of the subscriber registry.
 *
 * @param from The ThreadID of the sender publishing the message.
 * @param msg_type The message type to publish. Only subscribers registered
 *                 for this type will receive the message.
 * @param data The payload associated with the message. Can be any type
 *             compatible with msg_payload_t.
 *
 * @note If no subscribers are registered for the message type, a warning
 *       is printed to stdout indicating that the message will not be delivered.
 */
void MessageBus::publish(ThreadID from, MsgType msg_type, const msg_payload_t& data) {
    std::lock_guard<std::mutex> lock(bus_mtx);
    auto it = subscribers.find(msg_type); // Find subscribers to the message tyep
    if (it != subscribers.end()) { // Check if any one is subscribed to the message type
        msg_bus_message msg{from, msg_type, data};
        for (auto& sub : it->second) { // Publishes the message to all the subscribers
            sub->push(msg);
        }
    }else{
        std::cout<<"\033[1;33mWarning:\033[0m Publishing to topic "<< static_cast<int>(msg_type)<<" no one is subscribed to. See enum class MsgType in app/message_types.h"<<std::endl;
    }
}


/**
 * @brief Publishes a message without payload to all subscribers of the given type.
 *
 * This is a convenience overload for publishing messages that do not carry
 * any payload. It internally calls the main publish() function with a
 * std::monostate payload.
 *
 * @param from The ThreadID of the sender publishing the message.
 * @param msg_type The message type to publish.
 *
 * @see publish(ThreadID, MsgType, const msg_payload_t&)
 */
void MessageBus::publish(ThreadID from, MsgType msg_type){
    publish(from, msg_type, std::monostate{});
}