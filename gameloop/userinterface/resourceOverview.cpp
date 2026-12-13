//
// Created by tobias on 03.12.26.
//

#include "../../header/UIClasses.hpp"

// TODO: make the layout for the text from 4x3 to 2x5
void UI::RESOURCES::GENERAL::draw() {
    SDL_Renderer* rend {SDL::WINDOW::rend};

    // used for the big portion of the text
    static SDL_Rect advInfoRect {};
    static SDL_Rect basicInfoRect {};

    // how much space is between rect and screen border
    constexpr int screenOffset {3};

    const SDL_Rect newRect {
        10,
        10,
        advInfoRect.w + advInfoRect.x,
        basicInfoRect.h + basicInfoRect.y,
    };

    SDL_SetRenderDrawColor(rend, baseColor.r, baseColor.g, baseColor.b, baseColor.a);
    SDL_RenderFillRect(rend, &newRect);
    SDL_SetRenderDrawColor(rend, borderColor.r, borderColor.g, borderColor.b, borderColor.a);

    for (int i {0}; i < 3; i++) {
        SDL_Rect borderRect {
            newRect.x + i,
            newRect.y + i,
            newRect.w - i * 2,
            newRect.h - i * 2
        };

        SDL_RenderDrawRect(rend, &borderRect);
    }

    //
    //  Text
    //

    // basic infos (eg. citizen)-
    [rend, newRect] {
        const std::string text {
            "Troops: "      + std::to_string(PLAYER::military.troops)           + "\n"
            "Civilians: "   + std::to_string(PLAYER::citizen.citizen)           + "\n"
            "Money: "       + std::to_string(PLAYER::resources.money)           + "\n"
            "Total Tiles: " + std::to_string(PLAYER::playerTiles.size())
        };

        SDL_Surface* textSurface = TTF_RenderUTF8_Blended_Wrapped(
            fonts.terminessNormal,
            text.c_str(),
            textColor,
           0
        );

        SDL_Texture* textTex =  SDL_CreateTextureFromSurface(rend, textSurface);

        const int textWidth   {textSurface->w};
        const int textHeight  {textSurface->h};

        SDL_FreeSurface(textSurface);

        // space between ui rect and text
        constexpr int textSpacing {10};

        const SDL_Rect textRect {
            .x = newRect.x + textSpacing,
            .y = newRect.y + textSpacing,
            .w = textWidth,
            .h = textHeight
        };

        SDL_RenderCopy(rend, textTex, nullptr, &textRect);

        basicInfoRect = textRect;
    }();

    // draw a line
    const SDL_Rect line {
        basicInfoRect.x + basicInfoRect.w + 10,
        newRect.y + 5,
        basicInfoRect.x + basicInfoRect.w + 10,
        newRect.y + newRect.h - 10
    };

    constexpr int lineWidth {3};

    SDL_SetRenderDrawColor(rend, borderColor.r, borderColor.g, borderColor.b, borderColor.a);
    for (int i {0}; i < lineWidth; i++) {
        SDL_RenderDrawLine(rend, line.x + i, line.y, line.w + i, line.h);
    }

    // second text for resource overview
    [rend, newRect, line] {
        const auto& playerRes = PLAYER::resources;

        const std::string text {
            "Wood: "    + std::to_string(playerRes.wood)    + "    "
            "Oil: "     + std::to_string(playerRes.oil)     + "\n"
            "Stone: "   + std::to_string(playerRes.stone)   + "   "
            "Clothes: " + std::to_string(playerRes.clothes) + "\n"
            "Steel: "   + std::to_string(playerRes.steel)   + "   "
            "Weapons: " + std::to_string(playerRes.weapons)
        };

        SDL_Surface* textSurface = TTF_RenderUTF8_Blended_Wrapped(
            fonts.terminessNormal,
            text.c_str(),
            textColor,
            0
        );

        SDL_Texture* textTex =  SDL_CreateTextureFromSurface(rend, textSurface);

        const int textWidth   {textSurface->w};
        const int textHeight  {textSurface->h};

        SDL_FreeSurface(textSurface);

        // space between ui rect and text
        constexpr int textSpacing {10};

        const SDL_Rect textRect {
            line.x + textSpacing + lineWidth,
            newRect.y + textSpacing,
            textWidth,
            textHeight
        };

        SDL_RenderCopy(rend, textTex, nullptr, &textRect);

        advInfoRect = textRect;
    }();
}