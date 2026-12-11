#include <pigpio.h>
#include <iostream>
#include <unistd.h>
#include <csignal>


#include "main.hpp"
#include "engine_controller.hpp"
#include "steering.hpp"
#include "receiver.hpp"

 
void interruptHandler(int) {
    gpioTerminate();
    exit(1);
}

int main() {
    if (gpioCfgClock(1, 1, 0) < 0) {
        throw std::runtime_error("gpioCfgClock(1us) failed");
    }
    
    if (gpioInitialise() < 0) {
        throw std::runtime_error("gpioInitialise failed. Did you use sudo?");
    }

    signal(SIGINT, interruptHandler);   // for ctrl+c

    EngineController engines({5, 6, 13, 26});
    
    for (int i = 0; i < 1000; ++i) {
        engines.disarm();
        gpioSleep(PI_TIME_RELATIVE, 0, 2000);
    }

    for (int i = 0; i < 1000; ++i) {
        engines.disarm();
        gpioSleep(PI_TIME_RELATIVE, 0, 2000);
    }

    for (int i = 0; i < 1000; ++i) {
        engines.setThrottles({0.1f, 0.1f, 0.1f, 0.1f});
        gpioSleep(PI_TIME_RELATIVE, 0, 2000);
    }
    /* 

    Receiver receiver(8080);

    while (true) {
        std::array<float, 4> input;
        receiver.receiveInput(input);
        std::array<float, 4> throttles;
        receiver.input2Throttle(input, throttles);

        for (int i = 0; i < 4; i++) {
            throttles[i] /= 4.0f;
        }

        engines.setThrottles(std::vector<float>(throttles.begin(), throttles.end()));

        gpioSleep(PI_TIME_RELATIVE, 0, 2000);
    }

    */

    return 0;
}
