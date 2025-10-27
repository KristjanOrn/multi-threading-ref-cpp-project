#include <iostream>
#include <cstring>
#include <cstdlib>
#include <unistd.h>
#include <net/if.h>
#include <sys/ioctl.h>
#include <sys/socket.h>
#include <linux/can.h>
#include <linux/can/raw.h>

int main(int argc, char **argv) {
    const char *ifname = (argc > 1) ? argv[1] : "can0";

    // Create socket
    int s = socket(PF_CAN, SOCK_RAW, CAN_RAW);
    if (s < 0) {
        
        perror("socket");
        return 1;
    }

    // Locate the interface
    struct ifreq ifr {};
    std::strncpy(ifr.ifr_name, ifname, IFNAMSIZ - 1);
    if (ioctl(s, SIOCGIFINDEX, &ifr) < 0) {
        perror("ioctl");
        return 1;
    }

    // Bind the socket to the CAN interface
    struct sockaddr_can addr {};
    addr.can_family = AF_CAN;
    addr.can_ifindex = ifr.ifr_ifindex;
    if (bind(s, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
        perror("bind");
        return 1;
    }

    std::cout << "Listening on " << ifname << " ..." << std::endl;

    // Receive loop
    struct can_frame frame {};
    while (true) {
        int nbytes = read(s, &frame, sizeof(frame));
        if (nbytes < 0) {
            perror("read");
            break;
        }

        std::cout << "CAN ID: 0x" << std::hex << frame.can_id << std::dec
                  << " DLC: " << static_cast<int>(frame.can_dlc)
                  << " Data: ";

        for (int i = 0; i < frame.can_dlc; i++)
            std::cout << std::hex << static_cast<int>(frame.data[i]) << " ";

        std::cout << std::dec << std::endl;
    }

    close(s);
    return 0;
}
