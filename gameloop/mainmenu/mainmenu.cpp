//
// Created by Tobias on 17.12.26.
//

#include <SDL2/SDL.h>
#include <thread>

#include "../../header/misc/mainmenu.hpp"
#include "../../header/misc/generalClasses.hpp"

int MAIN_MENU::loop() {
    bool running {true};

    SDL_Event event;
    SDL_Renderer*& rend {SDL::WINDOW::rend};

    SDL_StartTextInput();

    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                SDL_StopTextInput();
                return -1;
            }
        }

        MAIN::input(event);
        MAIN::draw(rend);

        std::this_thread::sleep_for(std::chrono::milliseconds(16));
    }

    SDL_StopTextInput();
    return 0;
}
