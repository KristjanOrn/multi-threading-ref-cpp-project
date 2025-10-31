#include <iostream>
#include <thread>
#include "can_bus_thread/can_bus_thread.h"


/// @brief Constructor, Creates and starts the thread. Sets task config and or state if needed
can_bus_thread::can_bus_thread()
  :can_thread(&can_bus_thread::main, this), // member initializer list
  running(true)
{
  std::cout<<"Starting can bus thread"<<std::endl;
}

/// @brief Distructor, handles cleanup when thread exits
can_bus_thread::~can_bus_thread(){
  std::cout<<"Exiting can bus thread"<<std::endl;
  running = false;
  if(can_thread.joinable()){
    can_thread.join();
  }
}

/// @brief Takes in the received can message, gets timestamp of recived message and sends to consumer threads. 
void can_bus_thread::can_bus_message_handler(){
  // Sends queue message to data handling task
}

void can_bus_thread::main(){

  // Setup CAN bus interface, calls can init function containing setup code

  while(running){
    // Can bus read here. read is a blocking 
    can_bus_message_handler();
    std::this_thread::sleep_for(std::chrono::seconds(2));   // sleep for 2 seconds between 
  }
}