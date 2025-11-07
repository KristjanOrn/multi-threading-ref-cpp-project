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
  uint64_t count = 0;
  // Setup CAN bus interface, calls can init function containing setup code

  while(running){
    // Can bus read here. read is a blocking 



    // Some stuff to test messageing 
    msg_data_can_fraim data{
      count,
      123,
      2,
      {'a','b'}
    };
    bus.publish(ThreadID::CAN_BUS_THREAD, MsgType::CAN_FRAME, data);
    can_bus_message_handler();
    std::this_thread::sleep_for(std::chrono::seconds(1));   // sleep for 2 seconds between 
    msg_bus_message received = sub->wait_and_pop();

    // Process received message
    if (std::holds_alternative<msg_data_can_fraim>(received.data)) {
        auto can_msg = std::get<msg_data_can_fraim>(received.data);
        std::cout << "Received CAN frame:\n";
        std::cout << "  Timestamp: " << can_msg.timestamp << "\n";
        std::cout << "  CAN ID: " << std::hex << static_cast<int>(can_msg.can_id) << std::dec << "\n";
        std::cout << "  DLC: " << static_cast<int>(can_msg.dlc) << "\n";
        std::cout << "  Data: ";
        for(int i = 0; i < can_msg.dlc; i++) std::cout << can_msg.data[i] << " ";
        std::cout << "\n";
    }
    bus.publish(ThreadID::CAN_BUS_THREAD, MsgType::CONFIG_UPDATE);
    std::this_thread::sleep_for(std::chrono::seconds(1));   // sleep for 2 seconds between 
    received = sub->wait_and_pop();
    std::cout<<"from task: "<<static_cast<int>(received.from)<<std::endl;
    std::cout<<"msg type: "<<static_cast<int>(received.type)<<std::endl;
    count++;
  }
}