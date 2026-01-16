#include <iostream>
#include <thread>
#include <stop_token>
#include "app/message_bus.h"
#include "app/message_subscriber.h"
#include "can_bus_thread/can_bus_thread.h"
#include "app/message_types.h"
#include "can_bus_thread/message_handlers.h"
#include <assert.h>

namespace cbt{ // can bus thread

  /// @brief Constructor, Creates and starts the thread. Sets task config and or state if needed
  can_bus_thread::can_bus_thread(MessageBus& msg_bus, ThreadID thread_id)
    : bus(msg_bus),
      this_thread_id(thread_id)
  {
    sub = bus.subscribe({
      MsgType::CAN_FRAME,
      MsgType::CONFIG_UPDATE,
    });

  }
  
  can_bus_thread::~can_bus_thread(){
    //assert(!thread_.joinable());
  }

  void can_bus_thread::start(){
    if (thread_.joinable()) {
      return; // already running
    }
    std::cout<<"Starting can bus thread"<<std::endl;
    thread_ = std::jthread(&can_bus_thread::main, this);
    // TODO: Setup CAN bus interface, calls can init function containing setup code
  }

  /**
 * @brief Stops the thread main loop and joins the thread. NOTE: Can only be called from the owning thread. 
 */
  void can_bus_thread::stop(){
    thread_.request_stop();
    thread_.join();
  }

  /// @brief Takes in the received can message, gets timestamp of recived message and sends to consumer threads. 
  void can_bus_thread::can_bus_message_handler(){
    // Sends queue message to data handling task
    // Start by just pringing the can fraim with cout
  }

  void can_bus_thread::main(std::stop_token st){
    
    message_handler msg_handler;

    while(!st.stop_requested()){   
      // TODO: use eventfd and select() to allow thread to receive both CAN bus and msg_bus messages
      auto msg = sub->wait_and_pop(st);

      if(msg){ // check if message contains data
        msg_handler.handle_msg_bus_message(msg.value());
      }/*elseif(read can){
        //can_bus_message_handler();
      }*/
    }
    std::cout<<"Exiting Can Bus Thread!"<<std::endl;
  }
} // end of can bus thread name space
