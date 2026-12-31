#include "../../header/player/buildingsClasses.hpp"
#include "../../header/misc/generalClasses.hpp"
#include "../../header/dev/debugLogging.hpp"
#include "../../header/toolbox/textureRelated.hpp"
#include "../../header/toolbox/uncatagorized.hpp"
#include "../../header/map/terrainClasses.hpp"
#include "../../header/toolbox/collision.hpp"
#include "../../header/toolbox/mouse.hpp"

int BUILDING::FACTORY::init() {
    // Fabric Init
    TOOLBOX::TEX_RELATED::loadTexture(icons.clothingTex, "assets/Icon/factory/Fabric.png");

    // Metal Init
    TOOLBOX::TEX_RELATED::loadTexture(icons.steelTex, "assets/Icon/factory/Metal.png");

    // Oil Init
    TOOLBOX::TEX_RELATED::loadTexture(icons.oilTex, "assets/Icon/factory/Oil.png");

    // Stone Init
    TOOLBOX::TEX_RELATED::loadTexture(icons.stoneTex, "assets/Icon/factory/Stone.png");

    // Wood Init
    TOOLBOX::TEX_RELATED::loadTexture(icons.woodTex, "assets/Icon/factory/Wood.png");

    // Weapon Init
    TOOLBOX::TEX_RELATED::loadTexture(icons.weaponTex, "assets/Icon/factory/Weapon.png");

    LOG::INIT_SUCCESS("Loaded factory icons successfully");
    return 0;
}

bool BUILDING::inMouseCollision(const glm::ivec2 mouseGridPos, const std::vector<Building>& buildings) {
    for (const auto& building : buildings) {
        if (TOOLBOX::COLLISION::checkMouseCollision(mouseGridPos, building.hitbox)) {
            return true;
        }
    }

    return false;
}

bool BUILDING::FACTORY::facMouseCollision(glm::ivec2 mouseGridPos) {
    for (const auto& fac : factorys) {
        if (TOOLBOX::COLLISION::checkMouseCollision(mouseGridPos, fac.facRect)) {
            return true;
        }
    }

    return false;
}

void BUILDING::FACTORY::update() {
    // every sec update
    static float timer {};
    timer += MAIN::MAIN::deltaTime;

    if (timer >= 1) {

        for (auto& factory : factorys) {
            int multiplier {1};

            if (factory.onSpecField) multiplier = 2;

            auto& playerRes = PLAYER::resources;

            // apply factory production
            switch (factory.facType) {
                case FactoryType::clothing:
                    playerRes.clothes  += factory.level * 5 * multiplier;
                    break;
                case FactoryType::wood:
                    playerRes.wood     += factory.level * 6 * multiplier;
                    break;
                case FactoryType::stone:
                    playerRes.stone    += factory.level * 6 * multiplier;
                    break;
                case FactoryType::steel:
                    playerRes.steel    += factory.level * 4 * multiplier;
                    break;
                case FactoryType::oil:
                    playerRes.oil      += factory.level * 3 * multiplier;
                    break;
                case FactoryType::weapon:
                    playerRes.weapons  += factory.level * 4;
                    break;
                default: break;
            }
        }

        timer = 0;
    }
}

PLAYER::Resources_Def BUILDING::costsTransform(const BuildingCosts_Def cost) {
    PLAYER::Resources_Def res {};

    res.wood -= cost.wood;
    res.stone -= cost.stone;
    res.steel -= cost.steel;
    res.money -= cost.money;

    return res;
}

void BUILDING::FACTORY::removeResources(const FactoryType type) {

    using enum FactoryType;

    switch (type) {
        case clothing: {
            TOOLBOX::DEFAULT::updatePlayerRes(costsTransform(costs.clothingFac));
            break;
        }
        case wood: {
            TOOLBOX::DEFAULT::updatePlayerRes(costsTransform(costs.woodFac));
            break;
        }
        case stone: {
            TOOLBOX::DEFAULT::updatePlayerRes(costsTransform(costs.stoneFac));
            break;
        }
        case steel: {
            TOOLBOX::DEFAULT::updatePlayerRes(costsTransform(costs.steelFac));
            break;
        }
        case oil: {
            TOOLBOX::DEFAULT::updatePlayerRes(costsTransform(costs.oilFac));
            break;
        }
        case weapon: {
            TOOLBOX::DEFAULT::updatePlayerRes(costsTransform(costs.weaponFac));
            break;
        }
        default: break;
    }
}

// returns false if not enough resources are available
bool BUILDING::comparePlayerRes(const BuildingCosts_Def cost) {
    const auto &player {PLAYER::resources};

    if (player.wood  < cost.wood or
        player.stone < cost.stone or
        player.steel < cost.steel or
        player.money < cost.money) return false;

    return true;
}

// returns true if enough resources
bool BUILDING::FACTORY::checkForResources(const FactoryType type) {
    using enum FactoryType;

    // compare the player resources to the factory cost of each type
    switch (type) {
        case clothing: {
            if (comparePlayerRes(costs.clothingFac))
                return true;
            break;
        }

        case wood: {
            if (comparePlayerRes(costs.woodFac))
                return true;
            break;
        }

        case stone: {
            if (comparePlayerRes(costs.stoneFac))
                return true;
            break;
        }

        case oil: {
            if (comparePlayerRes(costs.oilFac))
                return true;
            break;
        }

        case steel: {
            if (comparePlayerRes(costs.steelFac))
                return true;
            break;
        }

        case weapon: {
            if (comparePlayerRes(costs.weaponFac))
                return true;
            break;
        }

        default: break;
    }

    return false;
}

void BUILDING::FACTORY::isOnSpecField(Building &building) {
    using enum FactoryType;

    switch (building.facType) {
        case clothing: {
            PLAYER::factorys.clothesFactorys++;
            for (const auto& cotton : TERRAIN::FOLIAGE::COTTON::cottonTiles) {
                if (TOOLBOX::COLLISION::checkHitboxCollision(building.hitbox, cotton)) {
                    building.onSpecField = true;
                    break;
                }
            }

            break;
        }
        case wood: {
            PLAYER::factorys.woodFactorys++;
            for (const auto& forest : TERRAIN::FOLIAGE::FOREST::forestTiles) {
                if (TOOLBOX::COLLISION::checkHitboxCollision(building.hitbox, forest)) {
                    building.onSpecField = true;
                    break;
                }
            }
            break;
        }
        case stone: {
            PLAYER::factorys.stoneFactorys++;
            for (const auto& stone : TERRAIN::FOLIAGE::STONE::stoneTiles) {
                if (TOOLBOX::COLLISION::checkHitboxCollision(building.hitbox, stone)) {
                    building.onSpecField = true;
                    break;
                }
            }
            break;
        }
        case steel: {
            PLAYER::factorys.steelFactorys++;
            for (const auto& stone : TERRAIN::FOLIAGE::STONE::stoneTiles) {
                if (TOOLBOX::COLLISION::checkHitboxCollision(building.hitbox, stone)) {
                    building.onSpecField = true;
                    break;
                }
            }
            break;
        }
        case oil: {
            PLAYER::factorys.oilFactorys++;
            for (const auto& oil : TERRAIN::FOLIAGE::OIL::oilTiles) {
                if (TOOLBOX::COLLISION::checkHitboxCollision(building.hitbox, oil)) {
                    building.onSpecField = true;
                    break;
                }
            }
            break;
        }
        case weapon: {
            PLAYER::factorys.weaponFactorys++;
        }
        default: break;
    }
}

void BUILDING::FACTORY::spawnNewFac(glm::ivec2 mousePos, FactoryType type) {
    // make new building
    Building building {};

    building.facType = type;
    SDL_Texture* temp {}; // temp storage for tex

    using enum FactoryType;

    // select the correct tex type
    switch (type) {
        case clothing:  temp = icons.clothingTex;   break;
        case wood:      temp = icons.woodTex;       break;
        case stone:     temp = icons.stoneTex;      break;
        case steel:     temp = icons.steelTex;      break;
        case oil:       temp = icons.oilTex;        break;
        case weapon:    temp = icons.weaponTex;     break;
        default: break;
    }

    if (temp != nullptr) building.facTex = temp;
    else return;

    // get tex size and resize it
    int width {}, height {};
    SDL_QueryTexture(temp, nullptr, nullptr, &width, &height);
    width /= 4;
    height /= 4;

    // find where to place the building
    glm::ivec2 tempPos {
        (mousePos.x * ADV_TERRAIN::tileSize) - width / 2,
        (mousePos.y * ADV_TERRAIN::tileSize) - height / 2,
    };

    // make factory hitbox
    constexpr int offset {10};

    building.hitbox = {
        tempPos.x - offset,
        tempPos.y - offset,
        width  + offset * 2,
        height + offset * 2
    };

    // check for colliding hitboxes
    for (const auto& factories : factorys) {
        if (TOOLBOX::COLLISION::checkHitboxCollision(building.hitbox, factories.hitbox)) return;
    }
    for (const auto& cities : CITY::citys) {
        if (TOOLBOX::COLLISION::checkHitboxCollision(building.hitbox, cities.hitbox)) return;
    }
    for (const auto& camps : MILITARYCAMP::camps) {
        if (TOOLBOX::COLLISION::checkHitboxCollision(building.hitbox, camps.hitbox)) return;
    }

    // get player resources
    if (PLAYER::citizen.citizen < 75) return;
    if (!checkForResources(type)) return;

    PLAYER::citizen.citizen -= 75;

    // check if fac is on specialized fields
    isOnSpecField(building);

    removeResources(type);

    // |=====================|
    // |    Setup Drawing    |
    // |=====================|

    // make fac Rect
    building.facRect = {
        tempPos.x,
        tempPos.y,
        width,
        height
    };

    // make the level counter
    TOOLBOX::DEFAULT::drawBuildingLevelCounter(
        1,
        building.hitbox,
        building.levelRect,
        building.levelTex
        );

    // push back
    factorys.push_back(building);
}

void BUILDING::FACTORY::mouseClick() {
    glm::ivec2 mousePos = TOOLBOX::MOUSE::findMousePos();
    glm::ivec2 mouseGridPos {mousePos * ADV_TERRAIN::tileSize};

    // hitbox check
    for (const auto& city : CITY::citys) {
        if (TOOLBOX::COLLISION::checkMouseCollision(mouseGridPos, city.hitbox)) {
            return;
        }
    }
    for (const auto& camp : MILITARYCAMP::camps) {
        if (TOOLBOX::COLLISION::checkMouseCollision(mouseGridPos, camp.hitbox)) {
            return;
        }
    }

    // checks if theres a factory
    for (auto& building : factorys) {

        // if click is inside an already existing building
        if (TOOLBOX::COLLISION::checkMouseCollision(mouseGridPos, building.hitbox)) {

            // check for resources
            if (PLAYER::citizen.citizen < 75) return;
            if (!checkForResources(building.facType)) return;

            // upgrade
            building.level += 1;

            // update player
            PLAYER::citizen.citizen -= 75;

            // shortes the enum
            using enum FactoryType;

            switch (building.facType) {
                case clothing: PLAYER::factorys.clothesFactorys++;  break;
                case wood:     PLAYER::factorys.woodFactorys++;     break;
                case stone:    PLAYER::factorys.stoneFactorys++;    break;
                case steel:    PLAYER::factorys.steelFactorys++;    break;
                case oil:      PLAYER::factorys.oilFactorys++;      break;
                case weapon:   PLAYER::factorys.weaponFactorys++;   break;
                default: break;
            }

            // update level counter
            TOOLBOX::DEFAULT::updateBuildingLevelCounter(
                building.level,
                building.hitbox,
                building.levelRect,
                building.levelTex
                );

            removeResources(building.facType);
        }
    }

    const int index = TOOLBOX::MOUSE::findMouseIndex();

    if (TERRITORY::layer[index].ownerID != 1) return;

    // if there isnt a factory then spawn a new one
    spawnNewFac(mousePos, static_cast<FactoryType>(uiBuildingIndex));
}
