#ifndef CAN_BUS_THREAD_MESSAGE_HANDLER_H
#define CAN_BUS_THREAD_MESSAGE_HANDLER_H

#include "app/message_types.h"

namespace cbt{ // can bus thread namespace

  class message_handler{

    public:
      void handle_msg_bus_message(struct msg_bus_message msg);
    
    private:
      void handle_config_update(msg_payload_t new_conf);

  };
}
#endif