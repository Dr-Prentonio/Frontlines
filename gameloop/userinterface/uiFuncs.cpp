//
// Created by tobias on 13.10.26.
//

//#include "../../header/UIClasses.hpp"
#include "../../header/generalClasses.hpp"
#include "../../header/generalFuncs.hpp"
#include "glm/glm.hpp"

// part of the game loop (child of main/draw)
void UI::UIManager(SDL_Renderer* rend, SDL_Event &e) {

    if (TOOLTIP::enable) TOOLTIP::surfaceMode(rend);

    // bottomLeftUI(rend);
    TOOL::SELECT::drawBar(e);

    if (TOOL::SELECT::index == TOOL::SELECT::build) {
        TOOL::BUILDTOOL::draw(e);
    }

    // renders the ui part for general overview
    RESOURCES::GENERAL::draw();
}