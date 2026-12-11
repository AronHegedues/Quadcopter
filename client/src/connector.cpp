#include <sys/socket.h>
#include <netinet/in.h>
#include <cstring>
#include <cstdlib>
#include <iostream>

#include "connector.hpp"


Connector::Connector(char *ipv4, uint16_t port)
    : IPV4(std::move(ipv4)), PORT(port) {
    
        sockfd = socket(AF_INET, SOCK_DGRAM, 0);
        if (sockfd < 0) {
            std::cerr << "socket creation failed" << std::endl;
            exit(EXIT_FAILURE);
        }

        // minimize the send buffer size to reduce latency
        int sndbuf = 2048; 
        if (setsockopt(sockfd, SOL_SOCKET, SO_SNDBUF, &sndbuf, sizeof(sndbuf)) < 0) {
            std::cerr << "Failed to set SO_SNDBUF: " << std::strerror(errno) << std::endl;
        }

        struct timeval tv {};
        tv.tv_sec = 0;
        tv.tv_usec = 100000; // 100 ms
        if (setsockopt(sockfd, SOL_SOCKET, SO_SNDTIMEO, &tv, sizeof(tv)) < 0) {
            std::cerr << "Failed to set SO_SNDTIMEO: " << std::strerror(errno) << std::endl;
        }
      
    
        memset(&servaddr, 0, sizeof(servaddr));
    
        servaddr.sin_family = AF_INET;              
        servaddr.sin_port = htons(PORT);          
        servaddr.sin_addr.s_addr = inet_addr(IPV4); 
}

Connector::~Connector() {
    close(sockfd);
}

void Connector::sendThrottle(std::array<float, 4> throttles) {
    
    sendto(sockfd, throttles.data(), sizeof(throttles), MSG_CONFIRM,
           (const struct sockaddr *)&servaddr, sizeof(servaddr));
}
