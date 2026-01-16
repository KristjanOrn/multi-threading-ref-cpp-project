#include <iostream>
#include "can_bus_thread/message_handlers.h"
#include "app/message_types.h"

namespace cbt{ // can bus thread namespace

  void message_handler::handle_msg_bus_message(struct msg_bus_message msg){
    switch(msg.type){
      case MsgType::CONFIG_UPDATE:
        handle_config_update(msg.data);
        break;
      default:
        std::cout<<"Error, missing message handler for message type: "<<static_cast<int>(msg.type)<<", in can bus thread."<<std::endl;
    }
  }

  void message_handler::handle_config_update(msg_payload_t data){
    if(!std::holds_alternative<msg_data_config_update>(data)){
      std::cout<<"Error, in can bus thread, config update message handler received wrong data tyep in payload"<<std::endl;
      return;
    }
    auto new_conf = std::get<msg_data_config_update>(data);
    std::cout<<"Received new config in can bus thread, config id: "<<static_cast<int>(new_conf.conf_id)<<", new value: "<<new_conf.conf_val<<std::endl;
  }

}