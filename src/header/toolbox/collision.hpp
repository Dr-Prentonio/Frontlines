//
// Created by Tobias on 13.12.26.
//

#ifndef STRATEGIE_GAME_COLLISION_HPP
#define STRATEGIE_GAME_COLLISION_HPP

#include <SDL2/SDL.h>
#include "../map/advTerrain.hpp"

namespace TOOLBOX::COLLISION {

    // |============================================|
    // |    Check Mouse Collision X Box Collider    |
    // |============================================|

    bool checkMouseCollision(glm::ivec2 mouse, const SDL_Rect &hitbox);

    // |=========================================|
    // |    Check Box Collider X Box Collider    |
    // |=========================================|

    bool checkHitboxCollision(
        const SDL_Rect &boxA,    // AABB hitbox 1
        const SDL_Rect &boxB     // AABB hitbox 2
        );

    // |=================================|
    // |    Check out of Bounds (Tile)   |
    // |=================================|

    bool tileOutOfBounds(glm::ivec2 tilePos);
}

#endif //STRATEGIE_GAME_COLLISION_HPP
