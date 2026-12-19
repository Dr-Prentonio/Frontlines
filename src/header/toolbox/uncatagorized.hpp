//
// Created by Tobias on 13.12.26.
//

#ifndef STRATEGIE_GAME_UNCATAGORIZED_HPP
#define STRATEGIE_GAME_UNCATAGORIZED_HPP

// HEADER
#include "../player/playerHeader.hpp"
#include "../map/advTerrain.hpp"
#include "../misc/generalClasses.hpp"
#include "../dev/debugLogging.hpp"
#include "../misc/UIClasses.hpp"

// MAIN
#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>

namespace TOOLBOX::DEFAULT {

    // |===================================|
    // |    Add/Remove Player Resources    |
    // |===================================|

    // +/- player resources
    inline void updatePlayerRes(
        const PLAYER::Resources_Def& updated
        ) {

        auto& playerRes {PLAYER::resources};

        playerRes.wood      += updated.wood;
        playerRes.stone     += updated.stone;
        playerRes.steel     += updated.steel;
        playerRes.clothes   += updated.clothes;
        playerRes.oil       += updated.oil;
        playerRes.weapons   += updated.weapons;
        playerRes.money     += updated.money;
    }

    // |====================================================|
    // |    Setup for Buildings Level in the Bottom Left    |
    // |====================================================|

    inline void drawBuildingLevelCounter(
        const int level,                    // level of building
        const SDL_Rect& hitbox,             // hitbox of building
        SDL_Rect& levelCounterRect,         // drect of the level textbox
        SDL_Texture*& levelCounterTexture   // tex of the level text
        ) {

        // transform int level -> sdl Texture
        std::string text {std::to_string(level)};

        SDL_Surface *textSurface {
            TTF_RenderUTF8_Solid(
                UI::FONTS::robotoMonoBold,
                text.c_str(),
            {30, 30, 30, 255}
            )};

        SDL_Texture *numberTex {SDL_CreateTextureFromSurface(MAIN::WINDOW::rend, textSurface)};

        // check if everything went right
        if (textSurface == nullptr or numberTex == nullptr) {
            LOG::WARN("Couldnt create level Texture in toolbox func");

            SDL_FreeSurface(textSurface);
            SDL_DestroyTexture(numberTex);

            return;
        }

        // get double of the width and height of the text
        int textWidth   {textSurface->w * 2};
        int textHeight  {textSurface->h * 2};

        SDL_Rect drect {
            hitbox.x + 10,
            hitbox.y + hitbox.h - textHeight,
            textWidth,
            textHeight
        };

        // update tex & rect
        levelCounterTexture = numberTex;
        levelCounterRect = drect;

        // free memory
        SDL_FreeSurface(textSurface);
    }

    // |===========================================|
    // |    Updates the Buildings Level Counter    |
    // |===========================================|

    inline void updateBuildingLevelCounter(
        const int level,                    // level of the building
        const SDL_Rect& hitbox,             // hitbox of building
        SDL_Rect& levelCounterRect,         // drect of the level textbox
        SDL_Texture*& levelCounterTexture   // tex of the level text
        ) {
        SDL_Texture *temp   {};

        // make new tex
        std::string text {std::to_string(level)};
        SDL_Surface *textSurface {
            TTF_RenderUTF8_Solid(
                UI::FONTS::robotoMonoBold,
            text.c_str(),
            {30, 30, 30, 255}
            )};

        temp = SDL_CreateTextureFromSurface(MAIN::WINDOW::rend, textSurface);

        if (temp == nullptr or textSurface == nullptr) {
            LOG::ERR("Couldnt create level Texture");

            SDL_FreeSurface(textSurface);
            SDL_DestroyTexture(temp);

            return;
        }

        int textWidth  {textSurface->w * 2};
        int textHeight {textSurface->h * 2};

        SDL_Rect drect {
            hitbox.x + 10,
            hitbox.y + hitbox.h - textHeight,
            textWidth,
            textHeight
        };

        levelCounterRect = drect;
        levelCounterTexture = temp;

        // Free Memory
        SDL_FreeSurface(textSurface);
    }

    // |====================================================================|
    // |    Translates the raw building position into screen space cords    |
    // |====================================================================|

    inline SDL_Rect screenSpaceMapping(
        const SDL_Rect& object,
        const SDL_Rect& mapOffset
        ) {

        // local scale
        const float scale {ADV_TERRAIN::genericZoom * PLAYER::zoom};

        return {
            static_cast<int>(object.x * scale + mapOffset.x),
            static_cast<int>(object.y * scale + mapOffset.y),
            static_cast<int>(object.w * scale),
            static_cast<int>(object.h * scale)
        };
    }

    // |==============================|
    // |    Draw Border of an Rect    |
    // |==============================|

    inline void drawBorder(
        const SDL_Rect& rect,
        const int borderWidth
        ) {
        SDL_Renderer* rend {MAIN::WINDOW::rend};

        for (int i {0}; i < borderWidth; i++) {
            SDL_Rect borderRect {
                rect.x + i,
                rect.y + i,
                rect.w - i * 2,
                rect.h - i * 2
            };

            SDL_RenderDrawRect(rend, &borderRect);
        }
    }

}

#endif //STRATEGIE_GAME_UNCATAGORIZED_HPP
