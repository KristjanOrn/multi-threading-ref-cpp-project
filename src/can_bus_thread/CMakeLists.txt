# Include public headers for external users
target_include_directories(${ProjectName} PUBLIC 
  ${CMAKE_CURRENT_LIST_DIR}/inc
)

target_sources(${ProjectName} PRIVATE 
  src/can_bus_thread.cpp
  src/message_handlers.cpp
)