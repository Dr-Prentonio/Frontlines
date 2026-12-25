//
// Created by tobias on 13.10.26.
//

#include "../header/misc/generalClasses.hpp"
#include "glm/glm.hpp"

void UI::MINIMAP::draw() {
    SDL_Renderer* rend {MAIN::WINDOW::rend};

    constexpr int offset {10};

    const SDL_Rect drect {
        .x = MAIN::WINDOW::scale.x - texSize.x - offset,
        .y = offset,
        .w = texSize.x,
        .h = texSize.y
    };

    const SDL_Rect bgRect {
        .x = drect.x - 3,
        .y = drect.y - 3,
        .w = drect.w + 6,
        .h = drect.h + 6
    };

    position = bgRect;

    SDL_SetRenderDrawColor(
        rend,
        COLORS::borderColor.r,
        COLORS::borderColor.g,
        COLORS::borderColor.b,
        COLORS::borderColor.a
        );
    SDL_RenderFillRect(rend, &bgRect);

    SDL_RenderCopy(rend, minimap, nullptr, &drect);
}

// part of the game loop (child of main/draw)
void UI::UIManager(SDL_Renderer* rend, SDL_Event &e) {

    if (TOOLTIP::enable) TOOLTIP::surfaceMode(rend);

    // bottomLeftUI(rend);
    TOOL::SELECT::drawBar(e);

    if (TOOL::SELECT::index == TOOL::SELECT::ToolIndex::build) {
        TOOL::BUILDTOOL::draw(e);
    }

    if (DEBUG::enable) {
        DEBUG::draw();
    }

    // renders the ui part for general overview
    RESOURCE_OVERVIEW::draw();

    MINIMAP::draw();
}