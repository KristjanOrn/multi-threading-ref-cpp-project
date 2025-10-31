# Include public headers for external users
target_include_directories(${ProjectName} PUBLIC 
  ${CMAKE_CURRENT_LIST_DIR}/inc
)

target_sources(${ProjectName} PRIVATE 
  src/application.cpp
  src/message_bus.cpp
  src/message_subscriber.cpp
)