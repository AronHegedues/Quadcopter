#include <bits/stdc++.h>
#include <sys/socket.h>
#include <netinet/in.h>

#include "connector.hpp"


Connector::Connector(char *ipv4, uint16_t port)
    : IPV4(std::move(ipv4)), PORT(port) {
        int sockfd;
        struct sockaddr_in servaddr;
    
        sockfd = socket(AF_INET, SOCK_DGRAM, 0);
        if (sockfd < 0) {
            perror("socket creation failed");
            exit(EXIT_FAILURE);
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
