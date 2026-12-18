//
// Created by Tobias on 17.12.26.
//

#ifndef STRATEGIE_GAME_MAIN_MENU_HPP
#define STRATEGIE_GAME_MAIN_MENU_HPP

#include <iostream>

namespace MAIN_MENU {

    // main func of main menu, returns -1 if game should close
    int loop();

    namespace MAIN {
        void input(SDL_Event& event);
        void draw(SDL_Renderer* rend);
    }

    namespace UI {
        struct TextBox {
            SDL_Rect rect {};
            SDL_Color fill {}, border {};
            std::string content {};
            bool focused {};
        };

        inline UI::TextBox textTest {};
    }
}

#endif //STRATEGIE_GAME_MAIN_MENU_HPP
