//
// Created by tobias on 23.10.26.
//

#ifndef STRATEGIE_GAME_DEVMODECLASSES_HPP
#define STRATEGIE_GAME_DEVMODECLASSES_HPP

#include <SDL_ttf.h>
#include <SDL2/SDL.h>
#include <glm/glm.hpp>

#include <iostream>

namespace DEV_MODE {

    // main loop funcs
    int init();
    void labelInit();
    int loop();
    void draw();
    void input(SDL_Event &e);
    int cleanup();

    // window
    namespace WINDOW {
        constexpr glm::ivec2 size {800,400};

        inline SDL_Window* win     {};
        inline SDL_Renderer* rend  {};
    };

    // some basic ui funcs
    namespace UI {

        struct CheckBoxClass {
            bool checked {};
            SDL_Rect drect {};
            std::string description;
        };

        // checkBox 0 = god mode
        inline std::vector<CheckBoxClass> checkBoxes {};

        void initCheckBox(
            const SDL_Rect& drect,
            const std::string& description,
            bool preChecked = false
            );

        void drawCheckBox(const CheckBoxClass& checkBox);

        namespace TEXT {

            inline TTF_Font* labelFont {};

            struct LabelClass {
                SDL_Rect drect {};
                SDL_Texture* texture {};
            };

            inline std::vector<LabelClass> labels {};

            void initLabel(
                const SDL_Rect& drect,
                const std::string& text,
                int textScale = 24
                );
        }
    }
}

#endif //STRATEGIE_GAME_DEVMODECLASSES_HPP
