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

        // unused cuz i think it looks ass
        // TODO: get a better ui idea
    /*    const auto& playerRes = PLAYER::resources;

        static std::array<std::string, 3> text {};

        text[0] = {
            "Wood: " + std::to_string(playerRes.wood) + "\n"
            "Stone: " + std::to_string(playerRes.stone)
        };

        text[1] = {
            "Steel: " + std::to_string(playerRes.steel) + "\n"
            "Oil: " + std::to_string(playerRes.oil)
        };

        text[2] = {
            "Clothing: " + std::to_string(playerRes.clothes) + "\n"
            "Weapons: " + std::to_string(playerRes.weapons)
        };

        static std::array<SDL_Rect, 3> textRect {};

        glm::ivec2 dim {};
        SDL_Texture* textTex {};

        // space between ui rect and text
        constexpr int textSpacing {10};

        textTex = TOOLBOX::stringToTexture(text[0], textColor, dim);
        textRect[0] = {
            .x = line.x + textSpacing + lineWidth,
            .y = newRect.y + textSpacing,
            .w = dim.x,
            .h = dim.y
        };
        SDL_RenderCopy(rend, textTex, nullptr, &textRect[0]);

        textTex = TOOLBOX::stringToTexture(text[1], textColor, dim);
        textRect[1] = {
            .x = textRect[0].x + textRect[0].w + textSpacing,
            .y = newRect.y + textSpacing,
            .w = dim.x,
            .h = dim.y
        };
        SDL_RenderCopy(rend, textTex, nullptr, &textRect[1]);

        textTex = TOOLBOX::stringToTexture(text[2], textColor, dim);
        textRect[2] = {
            .x = textRect[1].x + textRect[1].w + textSpacing,
            .y = newRect.y + textSpacing,
            .w = dim.x,
            .h = dim.y
        };
        SDL_RenderCopy(rend, textTex, nullptr, &textRect[2]);

        advInfoRect = textRect[2]; */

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