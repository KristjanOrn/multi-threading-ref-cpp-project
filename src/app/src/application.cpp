#include <iostream>
#include <thread>
#include <atomic>
#include <chrono>
#include <csignal>
#include "app/application.h"
#include "app/message_types.h"

// Initialize running variable to true
std::atomic<bool> Application::running{true};

Application::Application()
  : canBus(bus, ThreadID::CAN_BUS_THREAD)
    // mqtt(bus), 
    //sensor(bus)
{
    std::signal(SIGINT, [](int){ running = false;});
    std::signal(SIGTERM, [](int){ running = false;});
}

void Application::stop(){

}

void Application::run(){

  canBus.start();
  
  while (running) {
    std::this_thread::sleep_for(std::chrono::seconds(1));
     // receive watch dog timest from threads here and handle thread watch dog timout by resterting the thread
  }
  canBus.stop();
}