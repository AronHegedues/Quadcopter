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
#include <array>


#include "receiver.hpp"


Receiver::Receiver(uint16_t PORT)
    : sockfd_(-1) {
        struct sockaddr_in servaddr;
      
        if ((sockfd_ = socket(AF_INET, SOCK_DGRAM, 0)) < 0) {
            std::cerr << "socket creation failed" << std::endl;
            exit(EXIT_FAILURE);
        }
      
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

void Receiver::receiveThrottle(std::array<float, 4> &throttles) {
    struct sockaddr_in cliaddr;
    socklen_t len = sizeof(cliaddr); 
    recvfrom(sockfd_, throttles.data(), sizeof(throttles), MSG_WAITALL,
                 (struct sockaddr *)&cliaddr, &len);
    
    
}