#include <SDL3/SDL.h>
#include <iostream>

// von https://glusoft.com/sdl3-tutorials/use-gamepads-joysticks-sdl3/
int main() {
  if (!SDL_HasGamepad()) {
    std::cout << "No gamepads connected.\n";
    SDL_Quit();
    return 0;
  }

  int count = 0;
  SDL_JoystickID *ids = SDL_GetGamepads(&count);
  SDL_Gamepad *gamepad = NULL;

  for (int i = 0; i < count; i++) {
    SDL_Gamepad *gamepd = SDL_OpenGamepad(ids[i]);
    if (gamepad == NULL) {
      gamepad = gamepd;
    }
    std::cout << "Gamepad connected: " << SDL_GetGamepadName(gamepd) << "\n";

    if (i > 0) {
      SDL_CloseGamepad(gamepd);
    }
  }

  if (!gamepad) {
    std::cerr << "Failed to open gamepad: " << SDL_GetError() << "\n";
    SDL_Quit();
    return 1;
  }
  bool running = true;
  SDL_Event event;
  const int DEADZONE = 9000;    // Thumbstick axis values range from SDL_JOYSTICK_AXIS_MIN (-32768) to SDL_JOYSTICK_AXIS_MAX (32768), and are centered within ~8000 of zero
  

  while (running) {
    while (SDL_PollEvent(&event)) {
      switch (event.type) {
      case SDL_EVENT_QUIT:
        running = false;
        break;
      case SDL_EVENT_GAMEPAD_AXIS_MOTION:
        if (event.gaxis.axis == SDL_GAMEPAD_AXIS_LEFTX &&
            event.gaxis.value > DEADZONE) {
          std::cout << "left axis right with value: " << event.gaxis.value << "\n";
        } else if (event.gaxis.axis == SDL_GAMEPAD_AXIS_LEFTX &&
                   event.gaxis.value < -DEADZONE) {
          std::cout << "left axis left with value: " << event.gaxis.value << "\n";
        }

        if (event.gaxis.axis == SDL_GAMEPAD_AXIS_LEFTY &&
            event.gaxis.value > DEADZONE) {
          std::cout << "left axis down with value: " << event.gaxis.value << "\n";
        } else if (event.gaxis.axis == SDL_GAMEPAD_AXIS_LEFTY &&
                   event.gaxis.value < -DEADZONE) {
          std::cout << "left axis up with value: " << event.gaxis.value << "\n";
        }
        if (event.gaxis.axis == SDL_GAMEPAD_AXIS_RIGHT_TRIGGER && event.gaxis.value > DEADZONE) {
          std::cout << "right trigger with value: " << event.gaxis.value << "\n";
        }
        break;
      }
      
    }
    SDL_Delay(16); // 16 ms
  }
}