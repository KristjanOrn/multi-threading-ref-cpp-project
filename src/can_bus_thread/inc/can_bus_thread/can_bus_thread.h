#ifndef CAN_BUS_THREAD_H
#define CAN_BUS_THREAD_H

#include <thread>

class can_bus_thread{
  public:
    // Variable declerations
    
    // Function declerations
    can_bus_thread();
    ~can_bus_thread();


  private:
    // Variable declerations
    std::thread can_thread;
    bool running;

    // Function declerations
    void can_bus_message_handler();
    void main();
};

#endif // CAN_BUS_THREAD_H end