#ifndef CAN_BUS_THREAD_H
#define CAN_BUS_THREAD_H

#include <thread>
#include <memory>
#include "app/message_subscriber.h"
#include "app/message_bus.h"
#include <atomic>

namespace cbt{
  class can_bus_thread{
    public:
      // Variable declerations
      
      // Function declerations
      explicit can_bus_thread(MessageBus& bus, ThreadID thread_id);
      ~can_bus_thread();
      void start();
      void stop();


    private:
      // Variable declerations
      std::jthread thread_;
      MessageBus& bus;
      std::shared_ptr<Subscriber> sub;
      int can_sockek;
      ThreadID this_thread_id;

      // Function declerations
      void can_bus_message_handler();
      void main(std::stop_token st);
      void message_bus_test(); 
  };
}
#endif // CAN_BUS_THREAD_H end