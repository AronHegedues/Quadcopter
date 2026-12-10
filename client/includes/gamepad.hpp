#ifndef GAMEPAD_HPP
#define GAMEPAD_HPP

#include <SDL3/SDL.h>
#include <array>

#define DEADZONE 5000

class Gamepad {
public:
    Gamepad();
    ~Gamepad();

    void startLoop();
    std::array<float, 4> getThrottles();

private:
    SDL_Gamepad *gamepad_;
};


#endif // GAMEPAD_HPP