//
// Created by Tobias on 13.12.26.
//

#ifndef STRATEGIE_GAME_TEXTURERELATED_HPP
#define STRATEGIE_GAME_TEXTURERELATED_HPP

#include <SDL2/SDL.h>
#include "../dev/debugLogging.hpp"
#include "../misc/UIClasses.hpp"

namespace TOOLBOX::TEX_RELATED {

    // |=====================|
    // |    LoD Generator    |
    // |=====================|

    inline void lodMaker(
        const int downScaling,        // downscaling multiplier
        SDL_Texture*& refTex,    // original texture
        SDL_Texture*& goalTex   // the lod texture
        ) {

        SDL_Renderer* rend {MAIN::WINDOW::rend};

        int originalWidth {}, originalHeight {};
        SDL_QueryTexture(refTex, nullptr, nullptr, &originalWidth, &originalHeight);

        glm::ivec2 lodSize {
            originalWidth / downScaling,
            originalHeight / downScaling
        };

        if (goalTex == nullptr) {

            LOG::INFO("generating new LoD");

            goalTex = SDL_CreateTexture(
                rend,
                SDL_PIXELFORMAT_RGBA8888,
                SDL_TEXTUREACCESS_TARGET,
                lodSize.x,
                lodSize.y
            );
        }

        if (goalTex == nullptr) {
            std::string err = SDL_GetError();
            LOG::ERR("Couldnt create LoD Tex " + err);
            return;
        }

        LOG::INIT_SUCCESS("LoD Created");

        SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "linear");

        SDL_SetRenderTarget(rend, goalTex);
        SDL_SetRenderDrawColor(rend, 0,0,0,0);
        SDL_RenderClear(rend);

        SDL_RenderCopy(rend, refTex, nullptr, nullptr);

        SDL_SetRenderTarget(rend, nullptr);

        int width {}, height {};
        SDL_QueryTexture(goalTex, nullptr, nullptr, &width, &height);

        LOG::INIT_SUCCESS("LoD: w " + std::to_string(width) + " h " + std::to_string(height));
    }

    // |=================================================|
    // |    Loades Texture from file into SDL_Texture    |
    // |=================================================|

    inline int loadTexture(
        SDL_Texture*& tex,
        const std::string& path
        ) {
        SDL_Surface* tempSurf = IMG_Load(path.c_str());
        tex = SDL_CreateTextureFromSurface(MAIN::WINDOW::rend, tempSurf);

        if (tex == nullptr) {
            std::string err = SDL_GetError();
            if (err.empty()) err = "couldnt get sdl error";
            LOG::INIT_ERR("Couldnt load " + path + " " + err);
            SDL_FreeSurface(tempSurf);
            return -1;
        }

        SDL_FreeSurface(tempSurf);
        LOG::INIT_SUCCESS("Loaded " + path);
        return 0;
    }

    // |========================|
    // |    Generate Minimap    |
    // |========================|

    inline int generateMinimap(
        SDL_Texture*&       refTex,
        const glm::ivec2    newScale,
        SDL_Texture*&       newTex
        ) {

        SDL_Renderer* rend {MAIN::WINDOW::rend};

        // create tex
        newTex = SDL_CreateTexture(
            rend,
            SDL_PIXELFORMAT_RGBA8888,
            SDL_TEXTUREACCESS_TARGET,
            newScale.x,
            newScale.y);

        if (newTex == nullptr) {
            std::string err = SDL_GetError();
            if (err.empty()) err = "couldnt get sdl error";
            LOG::INIT_ERR("Couldnt create minimap tex " + err);
            return -1;
        }

        // rend
        SDL_SetRenderTarget(rend, newTex);
        SDL_RenderCopy(rend, refTex, nullptr, nullptr);
        SDL_SetRenderTarget(rend, nullptr);

        return 0;
    }

    // |======================================|
    // |    Converts string to SDL_Texture    |
    // |======================================|

    inline SDL_Texture* stringToTexture (
        const std::string& text,
        const SDL_Color& fontColor,
        glm::ivec2& dimensions,
        TTF_Font* font = UI::FONTS::terminessNormal,
        const int wrapLength = 0
        ) {

        SDL_Renderer* rend {MAIN::WINDOW::rend};

        SDL_Surface* textSurface = TTF_RenderUTF8_Blended_Wrapped(
            font,
            text.c_str(),
            fontColor,
            wrapLength
        );

        SDL_Texture* textTex =  SDL_CreateTextureFromSurface(rend, textSurface);

        dimensions = {textSurface->w, textSurface->h};

        SDL_FreeSurface(textSurface);

        return textTex;
    }

    // |===============================|
    // |    Size in KB for Textures    |
    // |===============================|

    // gets the size of an sdl_texture in the vram in megabytes (MB)
    inline double getTextureVramSize(SDL_Texture*& tex, const std::string& textureName = "Name not set", const bool logging = true) {
        Uint32 format;
        int width, height;

        if (SDL_QueryTexture(tex, &format, nullptr, &width, &height) != 0) {
            LOG::ERR("Couldnt query tex: " + std::string(SDL_GetError()));
            return 0;
        }

        const int perPixel = SDL_BYTESPERPIXEL(format);
        const size_t vramSize = static_cast<size_t>(width) * height * perPixel;
        const double vramMB = static_cast<double>(vramSize) / (1024.0 * 1024.0);

        if (logging) LOG::INFO("Size of texture '" + textureName + "' in vram is " + std::to_string(vramMB) + "MB");
        return vramMB;
    }
}

#endif //STRATEGIE_GAME_TEXTURERELATED_HPP
