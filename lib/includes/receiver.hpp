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
    
    void receiveInput(std::array<float, 4> &input);
    void input2Throttle(const std::array<float, 4> &input, std::array<float, 4> &throttles);

private:
    int sockfd_;
};


#endif // SOCKET_HPP