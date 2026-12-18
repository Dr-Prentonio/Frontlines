//
// Created by Tobias on 17.12.26.
//

// own draw func for the main menu

#include <SDL2/SDL.h>

#include "../../header/misc/mainmenu.hpp"

void MAIN_MENU::MAIN::draw(SDL_Renderer* rend) {
    SDL_RenderClear(rend);

    SDL_SetRenderDrawColor(rend, 255,255,255,255);

    UI::textTest.rect = {
        .x = 100,
        .y = 100,
        .w = 200,
        .h = 50,
    };

    UI::textTest.fill = {
        .r = 255,
        .g = 255,
        .b = 255,
        .a = 255
    };

    UI::textTest.border = {
        .r = 200,
        .g = 200,
        .b = 200,
        .a = 200
    };

    SDL_RenderPresent(rend);
}