#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <unistd.h>
#include <cstring>
#include <cstdlib>
#include <iostream>


#include "receiver.hpp"


Receiver::Receiver(uint16_t PORT)
    : sockfd_(-1) {
        struct sockaddr_in servaddr;
      
        if ((sockfd_ = socket(AF_INET, SOCK_DGRAM, 0)) < 0) {
            std::cerr << "socket creation failed" << std::endl;
            exit(EXIT_FAILURE);
        }

        /* 
        // minimize the receive buffer size to reduce latency
        int recvbuf = 2048;
        if (setsockopt(sockfd_, SOL_SOCKET, SO_RCVBUF, &recvbuf, sizeof(recvbuf)) < 0) {
            std::cerr << "Failed to set SO_RCVBUF: " << std::strerror(errno) << std::endl;
        }

        struct timeval tv {};
        tv.tv_sec = 0;
        tv.tv_usec = 100000; // 100 ms
        if (setsockopt(sockfd_, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv)) < 0) {
            std::cerr << "Failed to set SO_RCVTIMEO: " << std::strerror(errno) << std::endl;
        }
        */
      
        memset(&servaddr, 0, sizeof(servaddr));
      
        servaddr.sin_family = AF_INET; 
        servaddr.sin_addr.s_addr = INADDR_ANY;
        servaddr.sin_port = htons(PORT);
      
        if (bind(sockfd_, (const struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
            std::cerr << "bind failed" << std::endl;
            exit(EXIT_FAILURE);
        }
}

Receiver::~Receiver() {
    if (sockfd_ >= 0) {
        close(sockfd_);
    }
}

void Receiver::receiveInput(std::array<float, 4> &input) {
    struct sockaddr_in cliaddr;
    socklen_t len = sizeof(cliaddr); 
    int resp = recvfrom(sockfd_, input.data(), sizeof(input), MSG_WAITALL,
                 (struct sockaddr *)&cliaddr, &len);

    if (resp < 0) {
        input.fill(0.0f);
    }
}

void Receiver::input2Throttle(const std::array<float, 4> &input, std::array<float, 4> &throttles) {
    float leftX = input[0];
    float leftY = input[1];
    float rightTrigger = input[2];
    float leftTrigger = input[3];

    throttles[0] = (leftY + leftX) * rightTrigger; // Front Left
    throttles[1] = (leftY - leftX) * rightTrigger; // Front Right
    throttles[2] = (leftY - leftX) * rightTrigger; // Rear Left
    throttles[3] = (leftY + leftX) * rightTrigger; // Rear Right

}