#include <iostream>
#include <thread>
#include "app/message_bus.h"
#include "app/message_subscriber.h"
#include "can_bus_thread/can_bus_thread.h"
#include "app/message_types.h"


/// @brief Constructor, Creates and starts the thread. Sets task config and or state if needed
can_bus_thread::can_bus_thread(MessageBus& msg_bus)
  :can_thread(&can_bus_thread::main, this), // member initializer list
  bus(msg_bus),
  running(true)
{
  sub = bus.subscribe({
    MsgType::CAN_FRAME
  });
  std::cout<<"Starting can bus thread"<<std::endl;
}

/// @brief Stops the thread main loop and joins the thread
void can_bus_thread::stop(){
  running = false;
  std::this_thread::sleep_for(std::chrono::seconds(2)); // Give thread time to stop running
  join_thread();
}

void can_bus_thread::join_thread(){
  std::cout<<"Exiting can bus thread"<<std::endl;
  if(can_thread.joinable()){
    can_thread.join();
  }else{
    std::cout<<"Unable to join can bus thread"<<std::endl;
  }
}


/// @brief Takes in the received can message, gets timestamp of recived message and sends to consumer threads. 
void can_bus_thread::can_bus_message_handler(){
  // Sends queue message to data handling task
}

void can_bus_thread::main(){
  int count = 0;
  // Setup CAN bus interface, calls can init function containing setup code

  while(running){
    // Can bus read here. read is a blocking 



    /*  Some stuff to test messageing 
    msg_bus_message msg{MsgType::CAN_FRAME, 
                      "CAN frame #" + std::to_string(count++)};
    bus.publish(msg);
    can_bus_message_handler();
    std::this_thread::sleep_for(std::chrono::seconds(1));   // sleep for 2 seconds between 
    msg_bus_message new_msg = sub->wait_and_pop();
    std::cout<<"Received message, data: "<<new_msg.data<<std::endl; */
  }
}