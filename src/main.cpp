#include <iostream>
#include <thread>
#include "can_bus_thread/can_bus_thread.h"


int main(void){
  std::cout<<"Running telemetry logger"<<std::endl;
  can_bus_thread can_1;
  std::cin.get();  // waits for user to press Enter, keeps application alive
  std::cout<<"Exiting application"<<std::endl;
  return 0;
}