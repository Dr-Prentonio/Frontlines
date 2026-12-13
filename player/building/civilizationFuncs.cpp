//
// Created by tobias on 18.10.26.
//

#include "../../header/buildingsClasses.hpp"
#include "../../header/generalClasses.hpp"
#include "../../header/generalFuncs.hpp"
#include "../../header/debugLogging.hpp"
#include "../../header/UIClasses.hpp"

// |==================|
// |    Small City    |
// |==================|

int BUILDING::CITY::init() {
    if (TOOLBOX::loadTexture(cityTex, "assets/Icon/city.png") != 0) return -1;

    LOG::INIT_SUCCESS("Loaded city icon");
    return 0;
}

void BUILDING::CITY::spawnNew(glm::ivec2 mousePos, bool debug) {
    Building building {};

    // texture size
    int width {}, height {};
    SDL_QueryTexture(cityTex, nullptr, nullptr, &width, &height);
    width /= 4;
    height /= 4;

    // find where to place the building
    glm::ivec2 tempPos {
        (mousePos.x * ADV_TERRAIN::tileSize) - width / 2,
        (mousePos.y * ADV_TERRAIN::tileSize) - height / 2,
    };

    constexpr int offset {15};

    // make city hitbox
    building.hitbox = {
        tempPos.x - offset,
        tempPos.y - offset,
        width  + offset * 2,
        height + offset * 2
    };

    // check player rec
    if (!comparePlayerRes(cost)) return;

    // check for collisions
    for (const auto boo : FACTORY::factorys) {
        if (TOOLBOX::checkHitboxCollision(building.hitbox, boo.hitbox)) return;
    }
    for (const auto foo : MILITARYCAMP::camps) {
        if (TOOLBOX::checkHitboxCollision(building.hitbox, foo.hitbox)) return;
    }

    // update player
    ++PLAYER::citizen.citysTotal;
    PLAYER::citizen.citizen += 100;

    TOOLBOX::updatePlayerRes(costsTransform(cost));

    // |============|
    // |    Draw    |
    // |============|

    // make city rect
    building.cityRect = {
        tempPos.x,
        tempPos.y,
        width,
        height
    };

    // make counter
    TOOLBOX::drawBuildingLevelCounter(
        1,
        building.hitbox,
        building.levelRect,
        building.levelTex
        );

    // update citys
    citys.push_back(building);
}

void BUILDING::CITY::mouseClick() {
    glm::ivec2 mousePos = TOOLBOX::findMousePos();
    glm::ivec2 mouseGridPos {mousePos * ADV_TERRAIN::tileSize};

    // if click is an buildings hitbox
    for (const auto factory : FACTORY::factorys) {
        if (TOOLBOX::checkMouseCollision(mouseGridPos, factory.hitbox)) {
            return;
        }
    }
    for (const auto camp : MILITARYCAMP::camps) {
        if (TOOLBOX::checkMouseCollision(mousePos, camp.hitbox)) {
            return;
        }
    }

    // if theres a city -> level up city
    for (auto& city : citys) {
        if (TOOLBOX::checkMouseCollision(mouseGridPos, city.hitbox)) {
            // checks if player has enough resources
            if (!comparePlayerRes(cost)) return;

            // update player
            TOOLBOX::updatePlayerRes(costsTransform(cost));

            ++city.level;

            PLAYER::citizen.citysTotal++;
            PLAYER::citizen.citizen += 400;

            TOOLBOX::updateBuildingLevelCounter(
                city.level,
                city.hitbox,
                city.levelRect,
                city.levelTex
                );

            return;
        }
    }

    int index = TOOLBOX::findMouseIndex();

    if (ADV_TERRAIN::mapTiles[index].type <= ADV_TERRAIN::TerrainType::SEA or TERRITORY::layer[index].ownerID != 1) return;

    spawnNew(mousePos, false);
}

void BUILDING::CITY::update() {
    static float timer {0};
    timer += SDL::MAIN::deltaTime;

    // every second
    if (timer >= 1) {
        for (const auto city : citys) {
            int offset = TOOLBOX::RANDOM::Int(-5, 5);

            PLAYER::citizen.citizen   += (5 + offset) * city.level;
        }
        timer = 0;
    }
}

// |=====================|
// |    Military Camp    |
// |=====================|

int BUILDING::MILITARYCAMP::init() {
    if (TOOLBOX::loadTexture(campTex, "assets/Icon/Military.png") != 0) return -1;

    LOG::INIT_SUCCESS("Loaded military camp icon");
    return 0;
}

void BUILDING::MILITARYCAMP::levelUp(auto& curCamp) {
    if (!comparePlayerRes(cost)) return;

    // remove resources from player
    TOOLBOX::updatePlayerRes(costsTransform(cost));

    // upgrade level
    ++curCamp.level;
    ++PLAYER::military.militaryCamps;

    // update counter
    TOOLBOX::updateBuildingLevelCounter(
        curCamp.level,
        curCamp.hitbox,
        curCamp.levelRect,
        curCamp.levelTex);
}

// called 60 times a second
void BUILDING::MILITARYCAMP::update() {
    static float timer {0};
    timer += SDL::MAIN::deltaTime;

    // every second
    if (timer >= 1) {

        for (const auto camp : camps) {
            // update player
            if (PLAYER::resources.clothes <= 0 or PLAYER::citizen.citizen <= 0) continue;

            int offset = TOOLBOX::RANDOM::Int(-5, 5);

            PLAYER::resources.clothes -= (5 + offset) * camp.level;
            PLAYER::citizen.citizen   -= (5 + offset) * camp.level;
            PLAYER::military.troops   += (5 + offset) * camp.level;
        }

        timer = 0;
    }
}

void BUILDING::MILITARYCAMP::spawnNew() {
    glm::ivec2 mousePos = TOOLBOX::findMousePos();
    Building building {};

    // texture size
    int width {}, height {};
    SDL_QueryTexture(campTex, nullptr, nullptr, &width, &height);
    width /= 4;
    height /= 4;

    // find where to place the building
    glm::ivec2 tempPos {
        (mousePos.x * ADV_TERRAIN::tileSize) - width / 2,
        (mousePos.y * ADV_TERRAIN::tileSize) - height / 2,
    };

    constexpr int offset {10};

    building.hitbox = {
        tempPos.x - offset,
        tempPos.y - offset,
        width  + offset,
        height + offset
    };

    // check player rec
    if (!comparePlayerRes(cost)) return;

    // check for collisions
    for (const auto boo : FACTORY::factorys) {
        if (TOOLBOX::checkHitboxCollision(building.hitbox, boo.hitbox)) return;
    }
    for (const auto foo : CITY::citys) {
        if (TOOLBOX::checkHitboxCollision(building.hitbox, foo.hitbox)) return;
    }

    // update player
    ++PLAYER::military.militaryCamps;

    TOOLBOX::updatePlayerRes(costsTransform(cost));

    // |============|
    // |    Draw    |
    // |============|

    // make city rect
    building.iconRect = {
        tempPos.x,
        tempPos.y,
        width,
        height
    };

    // make counter
    TOOLBOX::drawBuildingLevelCounter(
        1,
        building.hitbox,
        building.levelRect,
        building.levelTex
        );

    // update citys
    camps.push_back(building);
}

void BUILDING::MILITARYCAMP::mouseClick() {
    // mouse pos and mouse pos based on grid size
    glm::ivec2 mousePos = TOOLBOX::findMousePos();
    glm::ivec2 mouseGridPos {mousePos * ADV_TERRAIN::tileSize};

    // check for building collision
    for (const auto factory : FACTORY::factorys) {
        if (TOOLBOX::checkMouseCollision(mouseGridPos, factory.hitbox)) return;
    }
    for (const auto cities : CITY::citys) {
        if (TOOLBOX::checkMouseCollision(mousePos, cities.hitbox)) return;
    }

    // level up
    for (auto& camp : camps) {
        if (TOOLBOX::checkMouseCollision(mouseGridPos, camp.hitbox)) {
            levelUp(camp);
            return;
        }
    }

    int index = TOOLBOX::findMouseIndex();

    if (ADV_TERRAIN::mapTiles.at(index).type <= ADV_TERRAIN::TerrainType::SEA or TERRITORY::layer.at(index).ownerID != 1) return;

    spawnNew();
}
