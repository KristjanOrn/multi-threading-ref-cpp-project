#include <iostream>
#include <mqtt/async_client.h>

const std::string SERVER_ADDRESS{"tcp://test.mosquitto.org:1883"};
const std::string CLIENT_ID{"cpp_example_client"};
const std::string TOPIC{"test/topic"};

class callback : public virtual mqtt::callback
{
    void connection_lost(const std::string& cause) override {
        std::cout << "Connection lost: " << cause << std::endl;
    }

    void message_arrived(mqtt::const_message_ptr msg) override {
        std::cout << "Message arrived on topic: " << msg->get_topic() << "\n"
                  << "Payload: " << msg->to_string() << std::endl;
    }

    void delivery_complete(mqtt::delivery_token_ptr token) override {
        std::cout << "Delivery complete for token: "
                  << (token ? token->get_message_id() : -1) << std::endl;
    }
};

int main() {
    mqtt::async_client client(SERVER_ADDRESS, CLIENT_ID);
    callback cb;
    client.set_callback(cb);

    mqtt::connect_options connOpts;
    connOpts.set_clean_session(true);

    try {
        std::cout << "Connecting..." << std::endl;
        client.connect(connOpts)->wait();
        std::cout << "Connected." << std::endl;

        // Subscribe
        client.subscribe(TOPIC, 1)->wait();

        // Publish a message
        auto msg = mqtt::make_message(TOPIC, "Hello from C++!");
        msg->set_qos(1);
        client.publish(msg)->wait();

        std::this_thread::sleep_for(std::chrono::seconds(10));

        client.disconnect()->wait();
        std::cout << "Disconnected." << std::endl;
    }
    catch (const mqtt::exception& exc) {
        std::cerr << "Error: " << exc.what() << std::endl;
        return 1;
    }

    return 0;
}
