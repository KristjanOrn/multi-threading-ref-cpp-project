#include <iostream>
#include <thread>
#include "app/application.h"


int main(void){
  std::cout<<"Running telemetry logger"<<std::endl;
  std::cout << "Application running. Press Ctrl+C to stop.\n";
  Application app;
  app.run();
  std::cout<<"Exiting application"<<std::endl;
  return 0;
}