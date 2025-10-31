# Telemetry Logger - Application Module

## Overview

The `app` module contains the **Application class** and the **messaging system** for inter-thread communication. This module is designed to manage multiple continuously running threads in a clean, modular, and decoupled manner. Threads communicate through a **pub-sub message bus**, allowing for scalable, thread-safe message passing between independent tasks.


## Application Class Design

The `Application` class serves as the central orchestrator of the system:

- **Thread Ownership**: The Application class owns instances of all worker threads (e.g., `can_bus_thread`, `mqtt_thread`, `dbg-loggin-thread`, `sensor-thread`, `data-handling-thread`).
- **Startup and Shutdown**: Threads are created in the Application constructor and automatically joined on shutdown.
- **Signal Handling**: The Application class handles termination signals (`SIGINT`/`SIGTERM`) for clean shutdown of all threads.
- **Message Bus**: The Application contains a single instance of `MessageBus` that handles message routing between threads.

### Key Methods

- `Application::Application()`: Initializes the message bus and worker threads; sets up signal handlers.
- `Application::run()`: Main loop of the application; keeps the application alive until a shutdown signal is received.


## Thread Messaging Implementation

The messaging system is implemented as a **thread-safe pub-sub bus**:

### Components

1. **Message**
   ```cpp
   struct Message {
       MsgType type;       // Enum indicating message type
       std::string payload; // Message data (can be extended to binary or protobuf)
   };

Messages can represent any data produced by threads (e.g., CAN frames, sensor readings, configuration updates).

2. **MessageBus**

   * Handles publishing messages to all subscribers interested in a specific `MsgType`.
   * Ensures thread-safe delivery using mutexes.
   * Supports multiple subscribers per message type.

3. **Subscriber**

   * Each subscribing thread has its own `Subscriber` object.
   * Contains a thread-safe queue for messages delivered by the `MessageBus`.
   * Provides `wait_and_pop()` for blocking reads or `try_pop()` for non-blocking reads.

### Workflow

1. **Publishing a Message**

   ```cpp
   Message msg{MsgType::CAN_FRAME, "CAN data"};
   bus.publish(msg);
   ```

   The message bus delivers a copy of the message to all subscribers registered for `CAN_FRAME`.

2. **Subscribing to Messages**

   ```cpp
   sub = bus.subscribe({MsgType::CAN_FRAME});
   Message msg = sub->wait_and_pop();
   ```

   The thread receives only the messages it has subscribed to.

---

## Usage Instructions

### Using the Application Class

```cpp
#include "app/application.h"

int main() {
    Application app;
    app.run(); // Blocks until Ctrl+C or termination signal
    return 0;
}
```

* Threads are automatically started when the `Application` is constructed.
* Clean shutdown occurs when `run()` exits.

### Publishing Messages in a Thread

Inside a thread class:

```cpp
Message msg{MsgType::SENSOR_DATA, "Sensor value"};
bus.publish(msg);  // bus is a reference to Application's MessageBus
```

### Subscribing to Messages in a Thread

```cpp
sub = bus.subscribe({MsgType::CAN_FRAME, MsgType::CONFIG_UPDATE});
while (running) {
    Message msg = sub->wait_and_pop();  // blocks until a message is available
    // process message
}
```

---

## Adding Message Channels to the Bus

1. **Define a new message type** in `message_types.h`:

```cpp
enum class MsgType {
    CAN_FRAME,
    MQTT_PACKET,
    SENSOR_DATA,
    CONFIG_UPDATE,
    NEW_MESSAGE_TYPE   // Add new type here
};
```

2. **Subscribe threads to the new type**:

```cpp
sub = bus.subscribe({MsgType::NEW_MESSAGE_TYPE});
```

3. **Publish messages of the new type**:

```cpp
Message msg{MsgType::NEW_MESSAGE_TYPE, "Payload for new type"};
bus.publish(msg);
```

> All threads subscribed to `NEW_MESSAGE_TYPE` will automatically receive a copy.

---

## Notes

* Each thread has its own `Subscriber` queue; publishing is non-blocking for the sender.
* Multiple subscribers for the same message type are supported.
* Threads remain decoupled — they never directly reference each other, only the bus.
* This design scales easily with additional threads and message types.

---

