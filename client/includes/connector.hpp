#ifndef CONNECTOR_HPP
#define CONNECTOR_HPP

#include <cstdint>
#include <array>
#include <unistd.h>
#include <arpa/inet.h>

class Connector {
public:
    explicit Connector(char *ipv4, uint16_t port);
    ~Connector();
    
    void sendThrottle(std::array<float, 4> throttles); 

private:
    int sockfd;
    struct sockaddr_in servaddr;
    char *IPV4;
    uint16_t PORT;
};


#endif // SOCKET_HPP