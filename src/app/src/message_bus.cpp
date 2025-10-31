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

/**
     * @brief Subscribes a new listener to one or more message types on the message bus.
     *
     * This function creates a new shared @ref Subscriber instance that listens for
     * messages of the specified types. The subscriber is registered internally
     * to the message bus, and a shared pointer to it is returned to the caller.
     *
     * Ownership of the subscriber is shared between:
     * - The message bus (one reference per subscribed message type)
     * - The caller that receives the returned shared pointer
     *
     * The @ref Subscriber object remains valid as long as at least one shared
     * pointer (either in the message bus or held by the caller) still exists.
     * Once all references are released, the subscriber is automatically destroyed.
     *
     * @param types A set of message types that the new subscriber should listen to.
     *
     * @return std::shared_ptr<Subscriber> 
     *         A shared pointer to the newly created subscriber. The caller can
     *         use this object to receive messages or to signal when it no longer
     *         wishes to receive updates.
     *
     * @note Each message type in @p types adds one internal reference in the
     *       message bus. Therefore, the initial reference count for the subscriber
     *       will be @c types.size() + 1 after subscription.
     *
     * @see publish()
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
     * @brief Publishes a message to all subscribers registered for its type.
     *
     * This function delivers the given @ref msg_bus_message to every
     * @ref Subscriber that has previously subscribed to the same message type.
     * Each subscriber receives a copy of the message via its internal queue,
     * allowing multiple independent consumers to process the same data.
     *
     * The function is thread-safe — it acquires a lock on the internal
     * message bus mutex to prevent concurrent modifications of the
     * subscriber registry during message delivery.
     *
     * @param msg The message to publish. The @c msg.type field determines
     *            which subscribers will receive the message.
     *
     * @note If no subscribers are registered for the message type, the function
     *       exits silently without performing any action.
     *
     * @see subscribe()
     */
    void MessageBus::publish(const msg_bus_message& msg) {
        std::lock_guard<std::mutex> lock(bus_mtx);
        auto it = subscribers.find(msg.type); // Find subscribers to the message tyep
        if (it != subscribers.end()) { // Check if any one is subscribed to the message type
            for (auto& sub : it->second) { // Publishes the message to all the subscribers
                sub->push(msg);
            }
        }
    }