#include <iostream>
#include <thread>
#include "app/message_bus.h"
#include "app/message_subscriber.h"
#include "can_bus_thread/can_bus_thread.h"
#include "app/message_types.h"
#include "can_bus_thread/message_handlers.h"

namespace cbt{

  /// @brief Constructor, Creates and starts the thread. Sets task config and or state if needed
  can_bus_thread::can_bus_thread(MessageBus& msg_bus)
    :can_thread(&can_bus_thread::main, this), // member initializer list
    bus(msg_bus),
    running(true)
  {
    sub = bus.subscribe({
      MsgType::CAN_FRAME,
      MsgType::CONFIG_UPDATE
    });
    std::cout<<"Starting can bus thread"<<std::endl;
    // TODO: Setup CAN bus interface, calls can init function containing setup code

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
    // Start by just pringing the can fraim with cout
  }

  void can_bus_thread::main(){
    
    message_handler msg_handler;

    while(running){
      // TODO: Can bus read here. read is a blocking 
      can_bus_message_handler();
      
      // TODO: use eventfd and select() to allow thread to receive both CAN bus and msg_bus messages
      /* 
      message_bus_test(); // Called to send a message to its seld for testing purposes
      msg_bus_message received = sub->wait_and_pop();
      msg_handler.handle_msg_bus_message(received); */
    }
  }

  void can_bus_thread::message_bus_test(){
    msg_data_config_update new_conf{
      .conf_id = 12,
      .conf_val = 989
    };
    bus.publish(ThreadID::CAN_BUS_THREAD, MsgType::CONFIG_UPDATE, new_conf);
    std::this_thread::sleep_for(std::chrono::seconds(1));   // sleep for 1 seconds between 
  } 
}