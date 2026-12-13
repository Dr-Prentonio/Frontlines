//
// Created by Tobias on 13.12.26.
//

#ifndef STRATEGIE_GAME_MOUSE_HPP
#define STRATEGIE_GAME_MOUSE_HPP

#include "../terrain/advTerrain.hpp"
#include "../debugLogging.hpp"
#include "../playerHeader.hpp"

namespace TOOLBOX::MOUSE {

    // |===========================================|
    // |    Helper func for mouse related stuff    |
    // |===========================================|

    inline glm::ivec2 findMouseTile() {
        // constants
        static constexpr float tileSize = ADV_TERRAIN::tileSize;
        static constexpr float genericZoom = ADV_TERRAIN::genericZoom;

        glm::ivec2 mousePos {};
        SDL_GetMouseState(&mousePos.x, &mousePos.y);

        const float zoom = PLAYER::zoom;

        // calcs the mouse pos minus the world map offset
        const glm::vec2 mouseWorldPos {
            mousePos.x - PLAYER::camOffset.x * zoom,
            mousePos.y - PLAYER::camOffset.y * zoom
        };

        // calcs the tile size of the current players zoom
        // and the generic worlds scale (32 * 0.1f * 1f, for example)
        const float playerTileSize = tileSize * genericZoom * zoom;

        // calcs the tile cords that are under the mouse with std::floor
        // (std::floor basicly rounds to the next biggest/smallest number)
        const glm::ivec2 tilePos {
            std::floor(mouseWorldPos.x / playerTileSize),
            std::floor(mouseWorldPos.y / playerTileSize)
        };

        // checkup
        if (tilePos.x < 0 or
            tilePos.x >= ADV_TERRAIN::mapSize.x or
            tilePos.y < 0 or
            tilePos.y >= ADV_TERRAIN::mapSize.y) {

            return {0, 0};
        }

//        LOG::DEBUG("mouse click pos: " + std::to_string(tilePos.x) + ", " + std::to_string(tilePos.y));

        return tilePos;
    }

    // |============================================|
    // |    Find Mouse Position Relativ to Tiles    |
    // |============================================|

    inline glm::ivec2 findMousePos() {
        glm::ivec2 mousePos = findMouseTile();

        // check if tile is inside the world
        if (mousePos.x < 0) {
            LOG::ERR("pos err");
            return mousePos;
        }

        return mousePos;
    }

    // |==================================================|
    // |    Find the Index of the Tile under the Mouse    |
    // |==================================================|

    inline int findMouseIndex() {
        glm::ivec2 mousePos = findMouseTile();

        // check if tile is inside the world
        if (mousePos.x < 0) {
            LOG::ERR("index err");
            return -1;
        }

        return mousePos.x + mousePos.y * ADV_TERRAIN::mapSize.x;
    }

}

#endif //STRATEGIE_GAME_MOUSE_HPP
