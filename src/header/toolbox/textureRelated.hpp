//
// Created by Tobias on 13.12.26.
//

#ifndef STRATEGIE_GAME_TEXTURERELATED_HPP
#define STRATEGIE_GAME_TEXTURERELATED_HPP

#include <source_location>
#include <SDL2/SDL.h>
#include "../misc/UIClasses.hpp"

namespace TOOLBOX::TEX_RELATED {

    // |=====================|
    // |    LoD Generator    |
    // |=====================|

    void lodMaker(
        int             downScaling,    // downscaling multiplier
        SDL_Texture*&   refTex,         // original texture
        SDL_Texture*&   goalTex         // the lod texture
        );

    // |=================================================|
    // |    Loades Texture from file into SDL_Texture    |
    // |=================================================|

    int loadTexture(
        SDL_Texture*&       tex,
        const std::string&  path,
        std::source_location loc = std::source_location::current()
        );

    // |========================|
    // |    Generate Minimap    |
    // |========================|

    int generateMinimap(
        SDL_Texture*&       refTex,
        glm::ivec2          newScale,
        SDL_Texture*&       newTex
        );

    // |======================================|
    // |    Converts string to SDL_Texture    |
    // |======================================|

    SDL_Texture* stringToTexture (
        const std::string& text,
        const SDL_Color& fontColor,
        glm::ivec2& dimensions,
        TTF_Font* font = UI::FONTS::terminessNormal,
        int wrapLength = 0
        );

    // |===============================|
    // |    Size in KB for Textures    |
    // |===============================|

    // gets the size of an sdl_texture in the vram in megabytes (MB)
    double getTextureVramSize(
        SDL_Texture*& tex,
        const std::string& textureName = "Name not set",
        bool logging = true
    );
}

#endif //STRATEGIE_GAME_TEXTURERELATED_HPP
