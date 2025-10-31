#ifndef APPLICATION_H
#define APPLICATION_H

// Straight from Chat GPT, needs review and rewrite

class Application {
public:
    Application()
        : canBus(bus), mqtt(bus), sensor(bus)
    {
        std::signal(SIGINT, [](int){ running = false; });
        std::signal(SIGTERM, [](int){ running = false; });
    }

    void run() {
        std::cout << "Application running. Press Ctrl+C to stop.\n";
        while (running) {
            std::this_thread::sleep_for(std::chrono::seconds(1));
        }
        std::cout << "Exiting application\n";
    }

private:
    static std::atomic<bool> running;
    MessageBus bus;
    can_bus_thread canBus;
    mqtt_thread mqtt;
    sensor_thread sensor;
};

std::atomic<bool> Application::running{true};

#endif