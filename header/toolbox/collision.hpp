//
// Created by Tobias on 13.12.26.
//

#ifndef STRATEGIE_GAME_COLLISION_HPP
#define STRATEGIE_GAME_COLLISION_HPP

#include <SDL2/SDL.h>
#include "../terrain/advTerrain.hpp"

namespace TOOLBOX::COLLISION {

    // |============================================|
    // |    Check Mouse Collision X Box Collider    |
    // |============================================|

    inline bool checkMouseCollision(
        const glm::ivec2 mouse, // mouse position
        const SDL_Rect &hitbox  // hitbox of a object
        ) {
        if (mouse.x >= hitbox.x &&
            mouse.x < hitbox.x + hitbox.w &&
            mouse.y >= hitbox.y &&
            mouse.y < hitbox.y + hitbox.h) {
            return true;
            }

        return false;
    }

    // |=========================================|
    // |    Check Box Collider X Box Collider    |
    // |=========================================|

    inline bool checkHitboxCollision(
        const SDL_Rect &boxA,    // AABB hitbox 1
        const SDL_Rect &boxB     // AABB hitbox 2
        ) {
        if (boxA.x + boxA.w > boxB.x &&
            boxA.x < boxB.x + boxB.w &&
            boxA.y + boxA.h > boxB.y &&
            boxA.y < boxB.y + boxB.h) {
            return true;
            }

        return false;
    }

    // |=================================|
    // |    Check out of Bounds (Tile)   |
    // |=================================|

    inline bool tileOutOfBounds(const glm::ivec2 tilePos) {
        if (tilePos.x < 0 or
            tilePos.x > ADV_TERRAIN::mapSize.x - 1 or
            tilePos.y < 0 or
            tilePos.y > ADV_TERRAIN::mapSize.y - 1)
            return true;

        return false; // returns false if the tile isnt out of bouns (related to mapSize)
    }

}

#endif //STRATEGIE_GAME_COLLISION_HPP
