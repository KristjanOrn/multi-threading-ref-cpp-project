#ifndef CAN_BUS_THREAD_H
#define CAN_BUS_THREAD_H

#include <thread>
#include <memory>
#include "app/message_subscriber.h"
#include "app/message_bus.h"

class can_bus_thread{
  public:
    // Variable declerations
    
    // Function declerations
    can_bus_thread(MessageBus& bus);
    void stop();


  private:
    // Variable declerations
    std::thread can_thread;
    bool running;
    MessageBus& bus;
    std::shared_ptr<Subscriber> sub;

    // Function declerations
    void join_thread();
    void can_bus_message_handler();
    void main();
};

#endif // CAN_BUS_THREAD_H end