//
// Created by Tobias on 17.12.26.
//

#include <SDL2/SDL.h>
#include <thread>

#include "../header/misc/mainmenu.hpp"
#include "../header/misc/generalClasses.hpp"

// also checks if game is suppose to close
// TODO: i have a function that transforms string into a texture
int MAIN_MENU::loop(SDL_Renderer *& rend, SDL_Event& event) {

    SDL_StartTextInput();

    while (true) {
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
