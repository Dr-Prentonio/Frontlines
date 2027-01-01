//
// Created by Tobias on 24.12.26.
//

#include "../header/map/advTerrain.hpp"
#include "../header/misc/generalClasses.hpp"
#include "../header/misc/UIClasses.hpp"
#include "../header/toolbox/mouse.hpp"
#include "../header/toolbox/textureRelated.hpp"

void UI::DEBUG::getInfo() {
    namespace INFO = MAIN::DEBUG;

    static bool runOnce {false};
    if (!runOnce) {
        INFO::windowSize = MAIN::WINDOW::scale;
        INFO::seed = ADV_TERRAIN::seed;

        runOnce = true;
    }

    static float timer {};
    timer += MAIN::CORE::deltaTime;

    if (timer >= 0.5) {
        INFO::fps = static_cast<int>( 1.0 / MAIN::CORE::deltaTime);
        timer = 0;
    }

    INFO::mousePositionRaw = TOOLBOX::MOUSE::findMousePos();
    INFO::mousePositionWorld = INFO::mousePositionRaw * ADV_TERRAIN::tileSize;
    INFO::zoom = PLAYER::zoom;
}

void UI::DEBUG::draw() {
    namespace INFO = MAIN::DEBUG;

    // get fresh informations:
    getInfo();

    const std::string text {
        "F1 - DEBUG OVERVIEW -\n"
        "WindowSize: " + std::to_string(INFO::windowSize.x) + "x" + std::to_string(INFO::windowSize.y) + "\n"
        "RawMousePos: " + std::to_string(INFO::mousePositionRaw.x) + "x" + std::to_string(INFO::mousePositionRaw.y) + "\n"
        "WorldMousePos: " + std::to_string(INFO::mousePositionWorld.x) + "x" + std::to_string(INFO::mousePositionWorld.y) + "\n"
        "Zoom: " + std::to_string(INFO::zoom) + "\n"
        "Seed: " + std::to_string(INFO::seed) + "\n"
        "FPS: " + std::to_string(INFO::fps) + "\n"
        "DebugRendering: " + std::string(INFO::debugRendering ? "true" : "false") + " (F2)"
    };

    glm::ivec2 size {};
    debugText = TOOLBOX::TEX_RELATED::stringToTexture(
        text,
        (SDL_Color){.r = 255, .g = 255, .a = 255},
        size,
        FONTS::terminessBold
    );

    const SDL_Rect texRect {
        .x = MINIMAP::position.x,
        .y = MINIMAP::position.y + MINIMAP::position.h + 20,
        .w = size.x,
        .h = size.y
    };

    SDL_RenderCopy(MAIN::WINDOW::rend, debugText, nullptr, &texRect);
}
