#include <SDL3/SDL.h>
#include <SDL3/SDL_joystick.h>
#include <iostream>

#include "gamepad.hpp"

// from https://glusoft.com/sdl3-tutorials/use-gamepads-joysticks-sdl3/
Gamepad::Gamepad() {
    
    if (!SDL_Init(SDL_INIT_GAMEPAD)) {
        std::cerr << "SDL_Init failed: " << SDL_GetError() << std::endl;
    }

    if (!SDL_HasGamepad()) {
        std::cout << "No gamepads connected." << std::endl;
        SDL_Quit();
    }

    int count = 0;
    SDL_JoystickID *ids = SDL_GetGamepads(&count);
    gamepad_ = NULL;

    for (int i = 0; i < count; i++) {
        SDL_Gamepad *gamepd = SDL_OpenGamepad(ids[i]);
        if (gamepad_ == NULL) {
            gamepad_ = gamepd;
        }

        std::cout << "Gamepad connected: " << SDL_GetGamepadName(gamepd)
                  << std::endl;
    
        if (i > 0) {
            SDL_CloseGamepad(gamepd);
        }
    }

    SDL_free(ids);

    if (!gamepad_) {
        std::cerr << "Failed to open gamepad: " << SDL_GetError() << std::endl;
        SDL_Quit();
    }

}

Gamepad::~Gamepad() {
    SDL_CloseGamepad(gamepad_);
    SDL_Quit();
}

std::array<float, 4> Gamepad::getThrottles() {
    SDL_UpdateGamepads(); 
    
    float leftX = SDL_GetGamepadAxis(gamepad_, SDL_GAMEPAD_AXIS_LEFTX);
    float leftY = SDL_GetGamepadAxis(gamepad_, SDL_GAMEPAD_AXIS_LEFTY);
    float rightTrigger = SDL_GetGamepadAxis(gamepad_, SDL_GAMEPAD_AXIS_RIGHT_TRIGGER);
    float leftTrigger = SDL_GetGamepadAxis(gamepad_, SDL_GAMEPAD_AXIS_LEFT_TRIGGER);

    std::array<float, 4> throttles = {leftX, leftY, rightTrigger, leftTrigger};

    for (int i = 0; i < 4; i++) {
        if (std::abs(throttles[i]) < DEADZONE) {
            throttles[i] = 0;
        }
        throttles[i] /= SDL_JOYSTICK_AXIS_MAX;
    }

    return throttles;
}



