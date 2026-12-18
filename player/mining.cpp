//
// Created by tobias on 15.11.26.
//

#include "../header/misc/generalClasses.hpp"
#include "../header/map/terrainClasses.hpp"
#include "../header/map/advTerrain.hpp"
#include "../header/toolbox/collision.hpp"
#include "../header/toolbox/mouse.hpp"
#include "../header/toolbox/randomGen.hpp"
#include "../header/toolbox/uncatagorized.hpp"

void MINING::mouseClick() {
    const glm::ivec2 mousePos     = TOOLBOX::MOUSE::findMousePos();
    const glm::ivec2 mouseGridPos {mousePos * ADV_TERRAIN::tileSize};

    bool finalBreak {};

    // is this tile owned by a player -> true
    auto isOwnedByPlayer = [](const SDL_Rect& tile, const int playerID) {
        int index {
            (tile.x / ADV_TERRAIN::tileSize) + (tile.y / ADV_TERRAIN::tileSize) * ADV_TERRAIN::mapSize.x
        };

        if (TERRITORY::layer.at(index).ownerID == playerID) return true;
        return false;
    };

    // forests
    for (const auto forest : TERRAIN::FOLIAGE::FOREST::forestTiles) {
        if (TOOLBOX::COLLISION::checkMouseCollision(mouseGridPos, forest) and isOwnedByPlayer(forest, 1)) {
            TOOLBOX::DEFAULT::updatePlayerRes({.wood = 1});
            finalBreak = true;
            break;
        }
    }

    if (finalBreak) return;

    // stone (stone & steal)
    for (const auto stone : TERRAIN::FOLIAGE::STONE::stoneTiles) {
        if (TOOLBOX::COLLISION::checkMouseCollision(mouseGridPos, stone) and isOwnedByPlayer(stone, 1)) {

            int chance = TOOLBOX::RANDOM::Int(0, 5);
            int num = 0;
            if (chance >= 5) num = 1;

            TOOLBOX::DEFAULT::updatePlayerRes({.stone = 1, .steel = num});
            finalBreak = true;
            break;
        }
    }
}
