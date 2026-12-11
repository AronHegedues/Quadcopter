#include <array>
#include <iostream>
#include <SDL3/SDL.h>

#include "gamepad.hpp"
#include "connector.hpp"

// from https://glusoft.com/sdl3-tutorials/use-gamepads-joysticks-sdl3/
int main() {
    Gamepad gamepad;
    char *IPV4 = (char *) "192.168.178.161";
    Connector connector(IPV4, 8080);

    while (true) {
        std::array<float, 4> throttles = gamepad.getThrottles();
        for (int i = 0; i < 4; i++) {
            std::cout << "Throttle " << i << ": " << throttles[i] << std::endl;
        }
        connector.sendThrottle(throttles);
        SDL_Delay(8);
    }

    return 0;
}
