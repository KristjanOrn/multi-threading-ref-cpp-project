#ifndef APPLICATION_H
#define APPLICATION_H

#include <atomic>
#include "can_bus_thread/can_bus_thread.h"

class Application {
public:
    Application();
    void run();
    void stop();

private:
    static std::atomic<bool> running;
    MessageBus bus;
    cbt::can_bus_thread canBus;
    //mqtt_thread mqtt;
    //sensor_thread sensor;
};

#endif