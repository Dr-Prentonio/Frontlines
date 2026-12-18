//
// Created by Tobias on 17.12.26.
//

#include <SDL2/SDL.h>
#include <iostream>

#include "../../header/misc/mainmenu.hpp"

void MAIN_MENU::MAIN::input(SDL_Event& event) {

    std::string inputText {};

    if (event.type == SDL_TEXTINPUT) {
        inputText += event.text.text;
    }
    else if (event.type == SDL_KEYDOWN) {
        if (event.key.keysym.sym == SDLK_BACKSPACE and !inputText.empty()) {
            inputText.pop_back();
        }
    }

    UI::textTest.content += inputText;
}