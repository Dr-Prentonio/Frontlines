//
// Created by Tobias on 23.12.26.
//

#include "../../header/player/buildingsClasses.hpp"
#include "../../header/toolbox/textureRelated.hpp"
#include "../../header/dev/debugLogging.hpp"
#include "../../header/map/advTerrain.hpp"
#include "../../header/misc/generalClasses.hpp"
#include "../../header/toolbox/mouse.hpp"
#include "../../header/toolbox/uncatagorized.hpp"

int BUILDING::DOCKS::init() {
    if (TOOLBOX::TEX_RELATED::loadTexture(docksTex, "assets/Icon/dock.png") != 0) return -1;

    LOG::INIT_SUCCESS("initialized docks tex");
    return 0;
}

void BUILDING::DOCKS::spawnNew(const glm::ivec2 gridMousePos) {
    Building building {};

    glm::ivec2 texSize {};
    SDL_QueryTexture(docksTex, nullptr, nullptr, &texSize.x, &texSize.y);

    texSize /= 4;

    // calcs the middle of the icon
    const glm::ivec2 tempPos {
        gridMousePos.x - texSize.x / 2,
        gridMousePos.y - texSize.y / 2,
    };

    constexpr int hitboxOffset {15};

    building.hitbox = {
        .x = tempPos.x - hitboxOffset,
        .y = tempPos.y - hitboxOffset,
        .w = texSize.x + hitboxOffset * 2,
        .h = texSize.y + hitboxOffset * 2
    };

    if (!comparePlayerRes(cost)) return;

    PLAYER::military.docks++;
    TOOLBOX::DEFAULT::updatePlayerRes(costsTransform(cost));

    building.rect = {
        .x = tempPos.x,
        .y = tempPos.y,
        .w = texSize.x,
        .h = texSize.y
    };

    docks.push_back(building);
}

bool BUILDING::DOCKS::waterTilesNearby(const int index) {

    // range in which water tiles should be found
    constexpr int range {3};

    if (index - range <= 0 or index + range > ADV_TERRAIN::mapTiles.size()) return false;

    const auto check = [](const int tileIndex){
        if (ADV_TERRAIN::mapTiles.at(tileIndex).type == ADV_TERRAIN::TerrainType::SEA or
            ADV_TERRAIN::mapTiles.at(tileIndex).type == ADV_TERRAIN::TerrainType::DEEP_SEA) return true;

        return false;
    };

    for (int i {}; i < range; i++) {
        if (check(index + i) or
            check(index - i) or
            check(index + ADV_TERRAIN::mapSize.x) or
            check(index - ADV_TERRAIN::mapSize.x)) return true;
    }

    return false;
}

void BUILDING::DOCKS::mouseClick() {
    const glm::ivec2 rawMousePos = TOOLBOX::MOUSE::findMousePos();
    const glm::ivec2 gridMousePos = rawMousePos * ADV_TERRAIN::tileSize;

    // check for buildings collision (cant level up rn)
    // TODO: improve function to not check for mouse pos but instead for hitbox collisions
    if (inMouseCollision(gridMousePos, CITY::citys)         or
        inMouseCollision(gridMousePos, MILITARYCAMP::camps) or
        inMouseCollision(gridMousePos, docks)               or
        FACTORY::facMouseCollision(gridMousePos)) return;

    if (const int index = TOOLBOX::MOUSE::findMouseIndex();
        TERRITORY::layer.at(index).ownerID != 1 or
        ADV_TERRAIN::mapTiles.at(index).type != ADV_TERRAIN::TerrainType::SHORE or
        !waterTilesNearby(index)) return;

    spawnNew(gridMousePos);
}


