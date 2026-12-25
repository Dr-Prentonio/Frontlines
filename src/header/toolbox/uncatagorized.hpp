//
// Created by Tobias on 13.12.26.
//

#ifndef STRATEGIE_GAME_UNCATAGORIZED_HPP
#define STRATEGIE_GAME_UNCATAGORIZED_HPP

// HEADER
#include "../player/playerHeader.hpp"

// MAIN
#include <SDL2/SDL.h>

namespace TOOLBOX::DEFAULT {

    // |===================================|
    // |    Add/Remove Player Resources    |
    // |===================================|

    // +/- player resources
    void updatePlayerRes(const PLAYER::Resources_Def& updated);

    // |====================================================|
    // |    Setup for Buildings Level in the Bottom Left    |
    // |====================================================|

    void drawBuildingLevelCounter(
        int level,                    // level of building
        const SDL_Rect& hitbox,             // hitbox of building
        SDL_Rect& levelCounterRect,         // drect of the level textbox
        SDL_Texture*& levelCounterTexture   // tex of the level text
        );

    // |===========================================|
    // |    Updates the Buildings Level Counter    |
    // |===========================================|

    void updateBuildingLevelCounter(
        int level,                    // level of the building
        const SDL_Rect& hitbox,             // hitbox of building
        SDL_Rect& levelCounterRect,         // drect of the level textbox
        SDL_Texture*& levelCounterTexture   // tex of the level text
        );

    // |====================================================================|
    // |    Translates the raw building position into screen space cords    |
    // |====================================================================|

    SDL_Rect screenSpaceMapping(
        const SDL_Rect& object,
        const SDL_Rect& mapOffset
        );

    // |==============================|
    // |    Draw Border of an Rect    |
    // |==============================|

    void drawBorder(
        const SDL_Rect& rect,
        int borderWidth
        );
}

#endif //STRATEGIE_GAME_UNCATAGORIZED_HPP
