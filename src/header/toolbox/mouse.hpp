//
// Created by Tobias on 13.12.26.
//

#ifndef STRATEGIE_GAME_MOUSE_HPP
#define STRATEGIE_GAME_MOUSE_HPP

#include "../player/playerHeader.hpp"

namespace TOOLBOX::MOUSE {

    // |===========================================|
    // |    Helper func for mouse related stuff    |
    // |===========================================|

    glm::ivec2 findMouseTile();

    // |============================================|
    // |    Find Mouse Position Relativ to Tiles    |
    // |============================================|

    glm::ivec2 findMousePos();

    // |==================================================|
    // |    Find the Index of the Tile under the Mouse    |
    // |==================================================|

    int findMouseIndex();

}

#endif //STRATEGIE_GAME_MOUSE_HPP
