//
// Created by Tobias on 27.12.26.
//

#include "../header/expansionShip.hpp"

#include <algorithm>

#include "../header/dev/debugLogging.hpp"
#include "../header/map/advTerrain.hpp"
#include "../header/misc/generalClasses.hpp"
#include "../header/player/buildingsClasses.hpp"
#include "../header/toolbox/collision.hpp"
#include "../header/toolbox/mouse.hpp"
#include "../header/toolbox/textureRelated.hpp"

int EXPANSION_SHIP::init() {
    LOG::INFO("Initializing expansion ship");

    if (TOOLBOX::TEX_RELATED::loadTexture(shipSprite, "assets/Sprites/expanditionShip.png") != 0) {
        LOG::INFO("Could not load expansion ship sprite");
        return -1;
    }

    return 0;
}

void EXPANSION_SHIP::spawn() {
    if (const int mouseIndex = TOOLBOX::MOUSE::findMouseIndex();
        ADV_TERRAIN::mapTiles.at(mouseIndex).type != ADV_TERRAIN::TerrainType::SHORE or
        PLAYER::military.docks <= 0) return;

    const glm::ivec2 worldMousePos = TOOLBOX::MOUSE::findMousePos() * ADV_TERRAIN::tileSize;

    ExpansionShip newShip {};

    newShip.targetPos = worldMousePos;

    // TODO: make the ship spawn at the nearest seaport to the target pos
    newShip.currentPos = {
        BUILDING::DOCKS::docks.at(0).rect.x + textureSize.x / 2,
        BUILDING::DOCKS::docks.at(0).rect.y + textureSize.y / 2
    };

    newShip.rotation = Direction::North;

    // vector which ship has to move along
    newShip.moveVector = {
        worldMousePos.x - newShip.currentPos.x,
        worldMousePos.y - newShip.currentPos.y
    };

    LOG::DEBUG("ship vector: " + std::to_string(newShip.moveVector.x) + " x " + std::to_string(newShip.moveVector.y));

    for (int i {}; i < newShip.raycast.size(); ++i) {
        newShip.raycast[i].facingDirection = static_cast<Direction>(i);

        const float radiant {getRotation(static_cast<Direction>(i)) * (static_cast<float>(std::numbers::pi) / 180.0f)};

        const glm::vec2 origin {newShip.currentPos};

        newShip.raycast[i].targetPos = {
            origin.x + static_cast<float>(rayLength * ADV_TERRAIN::tileSize) * std::cos(radiant),
            origin.y + static_cast<float>(rayLength * ADV_TERRAIN::tileSize) * std::sin(radiant)
        };
    }

    ships.push_back(newShip);
}

void EXPANSION_SHIP::update() {
    static float timer {};
    timer += MAIN::CORE::deltaTime;

    if (timer >= 0.2f) {
        for (int x {}; x < ships.size(); x++) {
            auto& ship {ships[x]};

            ship.moveVector = {ship.targetPos - ship.currentPos};

            // update position (or delete ship if reached destiny)
            if (ship.currentPos.x >= ship.targetPos.x + 10 or
                ship.currentPos.x <= ship.targetPos.x - 10 or
                ship.currentPos.y >= ship.targetPos.y + 10 or
                ship.currentPos.y <= ship.targetPos.y - 10) {

                if (ship.dodgeVector.x == 0 or
                    ship.dodgeVector.y == 0
                    /* or rayLength * 1.5 <= glm::length((glm::vec2){ship.moveVector})*/) {
                    ship.currentPos += (glm::ivec2){
                        glm::sign(ship.moveVector.x) * glm::min(glm::abs(ship.moveVector.x), movementSpeed),
                        glm::sign(ship.moveVector.y) * glm::min(glm::abs(ship.moveVector.y), movementSpeed)
                    };
                    } else {
                        ship.currentPos += (glm::ivec2){
                            glm::sign(ship.dodgeVector.x) * glm::min(glm::abs(ship.dodgeVector.x), movementSpeed),
                            glm::sign(ship.dodgeVector.y) * glm::min(glm::abs(ship.dodgeVector.y), movementSpeed)
                        };
                    }
                } else {
                    const glm::ivec2 tilePos {
                        glm::round(ship.targetPos.x / 32),
                        glm::round(ship.targetPos.y / 32),
                    };
                    const int index {tilePos.x + tilePos.y * ADV_TERRAIN::mapSize.x};

                    TERRITORY::layer[index].ownerID = 1;

                    PLAYER::OwnedTiles newTile {
                        .pos = ship.targetPos,
                        .worldIndex = index
                    };
                    PLAYER::playerTiles.push_back(newTile);

                    ships.erase(ships.begin() + x);
                    continue;
                }

            // update raycasts
            for (int i {}; i < ship.raycast.size(); ++i) {
                auto& ray {ship.raycast[i]};

                ray.hasHit = false;

                const float radiant {
                    getRotation(static_cast<Direction>(i)) * (static_cast<float>(std::numbers::pi) / 180.0f)
                };

                const glm::vec2 origin {ship.currentPos};

                ray.targetPos = {
                    origin.x + static_cast<float>(rayLength * ADV_TERRAIN::tileSize) * std::cos(radiant),
                    origin.y + static_cast<float>(rayLength * ADV_TERRAIN::tileSize) * std::sin(radiant)
                };

                /*  old idea that doesnt work
                const glm::ivec2 tilePosUp     {ship.currentPos.x, static_cast<int>(glm::round((ship.currentPos.y - rayLength) / ADV_TERRAIN::tileSize))};
                const glm::ivec2 tilePosDown   {ship.currentPos.x, static_cast<int>(glm::round((ship.currentPos.y + rayLength) / ADV_TERRAIN::tileSize))};
                const glm::ivec2 tilePosRight  {static_cast<int>(glm::round((ship.currentPos.x + rayLength) / ADV_TERRAIN::tileSize)), ship.currentPos.y};
                const glm::ivec2 tilePosLeft   {static_cast<int>(glm::round((ship.currentPos.x - rayLength) / ADV_TERRAIN::tileSize)), ship.currentPos.y};

                const int topIndex {tilePosUp.x + tilePosUp.y * ADV_TERRAIN::tileSize};
                const int bottomIndex {tilePosDown.x + tilePosDown.y * ADV_TERRAIN::tileSize};
                const int rightIndex {tilePosRight.x }
                */

                /* check above tile
                {
                    const glm::ivec2 tilePos {
                        ship.currentPos.x,
                        static_cast<int>(glm::round((ship.currentPos.y - a * ADV_TERRAIN::tileSize) / ADV_TERRAIN::tileSize))
                    };

                    if (const int index {tilePos.x + tilePos.y * ADV_TERRAIN::tileSize};
                        ADV_TERRAIN::mapTiles[index].type >= ADV_TERRAIN::TerrainType::SHORE)
                        LOG::DEBUG("touching border");
                }
                */

                // if the tile isnt a watertile
                const glm::ivec2 tilePos {
                    glm::round(static_cast<float>(ray.targetPos.x) / static_cast<float>(ADV_TERRAIN::tileSize)),
                    glm::round(static_cast<float>(ray.targetPos.y) / static_cast<float>(ADV_TERRAIN::tileSize))
                };

                if (const int index {tilePos.x + tilePos.y * ADV_TERRAIN::mapSize.x};
                    TOOLBOX::COLLISION::tileOutOfBounds(tilePos) or
                    ADV_TERRAIN::mapTiles[index].type >= ADV_TERRAIN::TerrainType::SHORE)
                    ray.hasHit = true;

                ship.dodgeVector = {0, 0};

                if (ray.hasHit) {
                    const glm::ivec2 dodgePoint {
                        ship.currentPos.x + (ship.moveVector.y),
                        ship.currentPos.y - (ship.moveVector.x)
                    };

                    ship.dodgeVector = {dodgePoint - ship.currentPos};
                }
            }

            // update rotation (broken lwk)
            // abusing atan2 cuz sdl2 y-axis is pointing the wrong way
            const double foo /* just a placeholder var */ = (180.0 / std::numbers::pi) * std::atan2(ship.moveVector.x, ship.currentPos.y - ship.targetPos.y);
            const float degree = std::fmod(static_cast<float>(foo) + 360.0f, 360.0f); // fmod wraps the number between 0 and 360

            ship.rotation = static_cast<Direction>(degree / 45.0f);
        }

        timer = 0.0f;
    }
}