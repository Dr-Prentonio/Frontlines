//
// Created by tobias on 10.12.26.
//

#include "../../header/UIClasses.hpp"
#include "../../header/generalClasses.hpp"
#include "../../header/terrain/terrainClasses.hpp"
#include "../../header/terrain/advTerrain.hpp"

#include <random>
#include <vector>

#include "../../header/toolbox/collision.hpp"
#include "../../header/toolbox/mouse.hpp"
#include "../../header/toolbox/randomGen.hpp"

namespace {
    struct FetchNeighbours {
        int topIndex    {};
        int bottomIndex {};
        int leftIndex   {};
        int rightIndex  {};
    };

    struct PendingTiles {
        bool leftBlocked    {};
        bool rightBlocked   {};
        bool topBlocked     {};
        bool bottomBlocked  {};

        int troopCost   {};
        float timeCost  {};

        float currentTimer {};

        int globalIndex {};
    };

    struct TileData {
        int troopCost   {};
        float timeCost  {};
    };

    std::vector<PendingTiles> pendingTiles {};

    FetchNeighbours fetchNeighbour(int index) {

        const int width {ADV_TERRAIN::mapSize.x};
        const int height {ADV_TERRAIN::mapSize.y};

        const int x {index % width};
        const int y {index / width};

        // Init
        FetchNeighbours neg = {-1, -1, -1, -1};

        // Top & Bottom
        if (y > 0) neg.topIndex =  x + (y - 1) * width;
        if (y + 1 < height) neg.bottomIndex =  x + (y + 1) * width;

        // Left & Right
        if (x > 0) neg.leftIndex = (x - 1) + y * width;
        if (x + 1 < width) neg.rightIndex =  (x + 1) + y * width;

        return neg;
    }

    // fetch troop & time cost
    TileData fetchData(int index) {
        TileData data {};

        switch (ADV_TERRAIN::mapTiles.at(index).type) {
            // the bigger the number the longer it takes
            case ADV_TERRAIN::TerrainType::SHORE:
                data = {15, 6};         // Shore
                break;
            case ADV_TERRAIN::TerrainType::GRASS:
                data = {10,  3};        // Grass
                break;
            case ADV_TERRAIN::TerrainType::DESERT:
                data = {20,12};         // desert
                break;
            case ADV_TERRAIN::TerrainType::TAIGA:
                data = {15, 6};         // Taiga
                break;
            case ADV_TERRAIN::TerrainType::LOW_MOUNTAIN:
                data = {25, 12};        // low Mountain
                break;
            case ADV_TERRAIN::TerrainType::HIGH_MOUNTAIN:
                data = {35, 18};        // high mountain
                break;
            case ADV_TERRAIN::TerrainType::SNOW:
                data = { 50, 24};        // Snow
                break;
            default: return {};
        }

        if (TERRAIN::FOLIAGE::GENERAL::worldTileUsage.at(index)) {
            data.troopCost += 5;
            data.timeCost *= 2;
        }

        return data;
    }

    void checkTile(auto& tile) {
        if (tile.fullBoxed) return;

        if (tile.topBlocked &&
            tile.bottomBlocked &&
            tile.leftBlocked &&
            tile.rightBlocked) {

            tile.fullBoxed = true;
            int index {tile.worldIndex};
            TERRITORY::layer[index].color = Red;

            SDL_Renderer* rend {SDL::WINDOW::rend};
            SDL_SetRenderDrawBlendMode(rend, SDL_BLENDMODE_BLEND);
            SDL_SetRenderTarget(rend, TERRITORY::layerTexture);
            SDL_SetRenderDrawColor(rend,
                TERRITORY::layer[index].color.r,
                TERRITORY::layer[index].color.g,
                TERRITORY::layer[index].color.b,
                TERRITORY::layer[index].color.a);

            SDL_RenderFillRect(rend, &TERRITORY::layer[index].rect);
            SDL_SetRenderTarget(rend, nullptr);
            }
    }


    bool isAvailable(int index) {
        if (TERRITORY::layer[index].ownerID == 1) return false;

        // if is being already processed
        for (const auto pending : pendingTiles) {
            if (pending.globalIndex == index) return false;
        }

        return true;
    }
}

// updates the pending tiles (every frame)
void TERRITORY::updateLayer(float deltaTime) {
    if (pendingTiles.empty()) return;

    SDL_Renderer* rend {SDL::WINDOW::rend};

    for (int i = {}; i < pendingTiles.size(); i++) {

        if (pendingTiles[i].currentTimer >= pendingTiles[i].timeCost) {

            int index {pendingTiles[i].globalIndex};
            auto& updatedTile = TERRITORY::layer[index];

            int multiplier {1};
            if (!(TOOLBOX::RANDOM::Int(0, 4) >= 4)) multiplier = 4;

            if (PLAYER::military.troops < pendingTiles[i].troopCost / multiplier) {
                continue;
            }

            PLAYER::military.troops -= pendingTiles[i].troopCost / multiplier;

            updatedTile.ownerID = 1;
            updatedTile.color = Red_Border;

            PLAYER::OwnedTiles newTile {};

            newTile.worldIndex = index;
            newTile.bottomBlocked = pendingTiles[i].bottomBlocked;
            newTile.rightBlocked = pendingTiles[i].rightBlocked;
            newTile.topBlocked = pendingTiles[i].topBlocked;
            newTile.leftBlocked = pendingTiles[i].leftBlocked;

            PLAYER::playerTiles.push_back(newTile);

            pendingTiles.erase(pendingTiles.begin() + i);
            i--;

            SDL_SetRenderDrawBlendMode(rend, SDL_BLENDMODE_BLEND);
            SDL_SetRenderTarget(rend, TERRITORY::layerTexture);
            SDL_SetRenderDrawColor(rend,
                updatedTile.color.r,
                updatedTile.color.g,
                updatedTile.color.b,
                updatedTile.color.a);

            SDL_RenderFillRect(rend, &updatedTile.rect);
            SDL_SetRenderTarget(rend, nullptr);
        } else {
            static std::random_device device {};
            static std::mt19937 generator(device());

            std::uniform_real_distribution dis1(0.1f, 25.0f);
            std::uniform_real_distribution dis2(0.1f, 25.0f);

            pendingTiles[i].currentTimer +=
                (deltaTime * dis2(generator)) / dis1(generator); // kniga
        }
    }
}

// requesting new tiles (once every mouse click)
void TERRITORY::expandTerritory() {

    // loop
    for (int i = {}; i < PLAYER::playerTiles.size(); i++) {
        auto& tile = PLAYER::playerTiles.at(i);

        // check if fullboxed (if then continue)
        if (tile.fullBoxed) continue;

        int index {tile.worldIndex};
        FetchNeighbours neg = fetchNeighbour(index);

        // top check
        if (!tile.topBlocked) {
            int topIndex {neg.topIndex};

            checkTile(PLAYER::playerTiles[i]);

            if (neg.topIndex == -1 or ADV_TERRAIN::mapTiles[topIndex].type <= ADV_TERRAIN::TerrainType::SEA) {
                tile.topBlocked = true;
                continue;
            }

            if (isAvailable(topIndex)) {
                PendingTiles newTile {};

                newTile.bottomBlocked   = true;
                tile.topBlocked        = true;

                newTile.troopCost      = fetchData(tile.worldIndex).troopCost;
                newTile.timeCost       = fetchData(tile.worldIndex).timeCost;
                newTile.globalIndex    = topIndex;

                pendingTiles.push_back(newTile);
            } else {
                tile.topBlocked        = true;
            }
        }

        // bottom check
        if (!tile.bottomBlocked) {
            int bottomIndex {neg.bottomIndex};

            checkTile(PLAYER::playerTiles[i]);

            if (neg.bottomIndex == -1 or ADV_TERRAIN::mapTiles[bottomIndex].type <= ADV_TERRAIN::TerrainType::SEA) {
                tile.bottomBlocked = true;
                continue;
            }

            if (isAvailable(bottomIndex)) {
                PendingTiles newTile {};

                tile.bottomBlocked    = true;
                newTile.topBlocked     = true;

                newTile.troopCost      = fetchData(tile.worldIndex).troopCost;
                newTile.timeCost       = fetchData(tile.worldIndex).timeCost;
                newTile.globalIndex    = bottomIndex;

                pendingTiles.push_back(newTile);
            } else {
                tile.bottomBlocked    = true;
            }
        }

        // left check
        if (!tile.leftBlocked) {
            int leftIndex = {neg.leftIndex};

            checkTile(PLAYER::playerTiles[i]);

            if (neg.leftIndex == -1 or ADV_TERRAIN::mapTiles[leftIndex].type <= ADV_TERRAIN::TerrainType::SEA) {
                tile.leftBlocked = true;
                continue;
            }

            if (isAvailable(leftIndex)) {
                PendingTiles newTile {};

                tile.leftBlocked        = true;
                newTile.rightBlocked   = true;

                newTile.troopCost      = fetchData(tile.worldIndex).troopCost;
                newTile.timeCost       = fetchData(tile.worldIndex).timeCost;
                newTile.globalIndex    = leftIndex;

                pendingTiles.push_back(newTile);
            } else {
                tile.leftBlocked    = true;
            }
        }

        // right check
        if (!tile.rightBlocked) {
            int rightIndex {neg.rightIndex};

            checkTile(PLAYER::playerTiles[i]);

            if (neg.rightIndex == -1 or ADV_TERRAIN::mapTiles[rightIndex].type <= ADV_TERRAIN::TerrainType::SEA) {
                tile.rightBlocked = true;
                continue;
            }

            if (isAvailable(rightIndex)) {
                PendingTiles newTile {};

                tile.rightBlocked    = true;
                newTile.leftBlocked     = true;

                newTile.troopCost      = fetchData(tile.worldIndex).troopCost;
                newTile.timeCost       = fetchData(tile.worldIndex).timeCost;
                newTile.globalIndex    = rightIndex;

                pendingTiles.push_back(newTile);
            } else {
                tile.rightBlocked    = true;
            }
        }

        if (tile.topBlocked && tile.bottomBlocked && tile.leftBlocked && tile.rightBlocked) {
            if (tile.fullBoxed) continue;

            tile.fullBoxed = true;
            int index {tile.worldIndex};

            SDL_Renderer* rend {SDL::WINDOW::rend};

            layer[index].color = Red;

            SDL_SetRenderDrawBlendMode(rend, SDL_BLENDMODE_NONE);
            SDL_SetRenderTarget(rend, layerTexture);
            SDL_SetRenderDrawColor(rend,
                layer[index].color.r,
                layer[index].color.g,
                layer[index].color.b,
                layer[index].color.a);

            SDL_RenderFillRect(rend, &layer[index].rect);
            SDL_SetRenderTarget(rend, nullptr);
        }

        checkTile(tile);
    }
}

// gets called once per frame
void TERRITORY::updateTerritory() {
    if (mouseClick) {

        glm::ivec2 tilePos = TOOLBOX::MOUSE::findMousePos();

        // check if tile is inside the world
        if (!TOOLBOX::COLLISION::tileOutOfBounds(tilePos)) {

            int tileIndex = tilePos.x + tilePos.y * ADV_TERRAIN::mapSize.x;

            if (PLAYER::playerOwnsAKingdom == false and ADV_TERRAIN::mapTiles.at(tileIndex).type > ADV_TERRAIN::TerrainType::SEA) {
                spawnTerritory(tilePos, 6);
                PLAYER::playerOwnsAKingdom = true;
            } else {
                if (PLAYER::military.troops <= 0) return;
                expandTerritory();
            }
        }
        mouseClick = false;
    }
}