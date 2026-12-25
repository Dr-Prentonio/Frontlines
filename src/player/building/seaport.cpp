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

    // calcs the middle of the icon
    glm::ivec2 tempPos {
        gridMousePos.x - texSize.x / 2,
        gridMousePos.y - texSize.y / 2,
    };

    constexpr int hitboxOffset {15};

    building.hitbox = {
        tempPos.x - hitboxOffset,
        tempPos.y - hitboxOffset,
        texSize.x + hitboxOffset * 2,
        texSize.y + hitboxOffset * 2
    };

    if (!comparePlayerRes(cost)) return;

    PLAYER::military.docks++;
    TOOLBOX::DEFAULT::updatePlayerRes(costsTransform(cost));

    building.rect = {
        tempPos.x,
        tempPos.y,
        texSize.x,
        texSize.y
    };

    docks.push_back(building);
}

void BUILDING::DOCKS::mouseClick() {
    const glm::ivec2 rawMousePos = TOOLBOX::MOUSE::findMousePos();
    const glm::ivec2 gridMousePos = rawMousePos * ADV_TERRAIN::tileSize;

    // check for buildings collision (cant level up rn)
    if (inMouseCollision(gridMousePos, CITY::citys)         or
        inMouseCollision(gridMousePos, MILITARYCAMP::camps) or
        inMouseCollision(gridMousePos, docks)               or
        FACTORY::facMouseCollision(gridMousePos)) return;

    int index = TOOLBOX::MOUSE::findMouseIndex();
    if (TERRITORY::layer.at(index).ownerID != 1) return;

    spawnNew(gridMousePos);
}


