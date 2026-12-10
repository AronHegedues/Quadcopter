#include <bits/stdc++.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <unistd.h>

#include "receiver.hpp"


Receiver::Receiver(uint16_t PORT)
    : {
        struct sockaddr_in servaddr, cliaddr;
      
        if ((sockfd = socket(AF_INET, SOCK_DGRAM, 0)) < 0) {
          perror("socket creation failed");
          exit(EXIT_FAILURE);
        }
      
        memset(&servaddr, 0, sizeof(servaddr));
        memset(&cliaddr, 0, sizeof(cliaddr));
      
        // Filling server information
        servaddr.sin_family = AF_INET; // IPv4
        servaddr.sin_addr.s_addr = INADDR_ANY;
        servaddr.sin_port = htons(PORT);
      
        // Bind the socket with the server address
        if (bind(sockfd, (const struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
          perror("bind failed");
          exit(EXIT_FAILURE);
        }
      
        socklen_t len;

        len = sizeof(cliaddr); 
}

Receiver::~Receiver() {
    close(sockfd);
}

void Receive::receiveThrottle(std::array<float, 4> throttles) {
    recvfrom(sockfd, throttles.data(), sizeof(throttles), MSG_WAITALL,
                 (struct sockaddr *)&cliaddr, &len);
    
}
