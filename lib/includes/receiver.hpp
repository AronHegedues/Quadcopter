#ifndef RECEIVER_HPP
#define RECEIVER_HPP

#include <cstdint>
#include <array>
#include <unistd.h>
#include <arpa/inet.h>

class Receiver {
public:
    explicit Receiver(uint16_t PORT);
    ~Receiver();
    
    void receiveThrottle(std::array<float, 4> &throttles); 

private:
    int sockfd_;
    struct sockaddr_in cliaddr;
    int len;
};


#endif // SOCKET_HPP