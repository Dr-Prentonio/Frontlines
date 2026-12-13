//
// Created by tobias on 24.10.26.
//

#include <random>

#include "../../header/debugLogging.hpp"
#include "../../header/generalClasses.hpp"
#include "../../header/terrain/terrainClasses.hpp"

#include "../../header/terrain/advTerrain.hpp"
#include "../../header/toolbox/collision.hpp"
#include "../../header/toolbox/randomGen.hpp"

// |===============|
// |    General    |
// |===============|

glm::ivec4 checkNeighbour(int index) {

    // how to calc index:
    // left:   (x - 1) + y * mapSize.x
    // right   (x + 1) + y * mapSize.x
    // top:    x + (y - 1) * mapSize.x
    // bottom  x + (y + 1) * mapSize.x

    // top, bottom, left, right index
    glm::ivec4 neg {};

    static const int width  = {ADV_TERRAIN::mapSize.x};
    static const int height = {ADV_TERRAIN::mapSize.y};

    // what the flying fuck
    const int x = index % width;
    const int y = index / width;

    // Top & Bottom
    if (y > 0)
        neg.x = x + (y - 1) * width;

    if (y + 1 < height)
        neg.y = x + (y + 1) * width;

    // Left & Right
    if (x > 0)
        neg.z = (x - 1) + y * width;

    if (x + 1 < width)
        neg.w = (x + 1) + y * width;

    return neg;
}

// |===============|
// |    Forests    |
// |===============|

namespace LOCAL {

    // func to draw Tiles ngl
    inline void drawTiles(
        const int size,                     // size of the base
        const glm::ivec2 pos,               // pos of the center of the base
        const SDL_Color normalColor,        // color of the tiles
        std::vector<SDL_Rect>& tiles        // vector to safe tiles to
        ) {
        SDL_Renderer* rend {SDL::WINDOW::rend};

        for (int y = -size; y < size; y++) {
            for (int x = -size; x < size; x++) {

                float sqrt = std::sqrt(x * x + y * y);
                if (sqrt > size) continue;

                // cords + loop for perlin
                glm::vec2 noiseCords {
                    pos.x + x,
                    pos.y + y
                };

                // aplay perlin to radius
                float noise {glm::perlin(noiseCords * 0.06f)};
                float radius {size + noise * 8.0f};

                if (sqrt <= radius) {

                    glm::ivec2 kniga {noiseCords};

                    constexpr glm::ivec2 mapSize {ADV_TERRAIN::mapSize};
                    constexpr int tileSize {ADV_TERRAIN::tileSize};

                    // safety check
                    if (kniga.x < 0 ||
                        kniga.x >= mapSize.x - 1 ||
                        kniga.y < 0 ||
                        kniga.y >= mapSize.y - 1)
                        continue;

                    // check terrain type underneath
                    int index {kniga.x + kniga.y * mapSize.x};

                    if (ADV_TERRAIN::mapTiles[index].type <= ADV_TERRAIN::TerrainType::SHORE or
                        ADV_TERRAIN::mapTiles[index].type >= ADV_TERRAIN::TerrainType::LOW_MOUNTAIN or
                        ADV_TERRAIN::mapTiles[index].type == ADV_TERRAIN::TerrainType::DESERT) continue;

                    SDL_Rect drect {
                        kniga.x * tileSize,
                        kniga.y * tileSize,
                        tileSize,
                        tileSize
                    };

                    // check if theres already an forest tile
                    if (TERRAIN::FOLIAGE::GENERAL::isUsed.at(index)) continue;

                    // push back vectors
                    TERRAIN::FOLIAGE::GENERAL::isUsed.at(index) = true;
                    TERRAIN::FOLIAGE::GENERAL::worldTileUsage.at(index) = true;
                    tiles.push_back(drect);

                    //
                    //  Draw
                    //

                    SDL_SetRenderDrawBlendMode(rend, SDL_BLENDMODE_BLEND);
                    SDL_SetRenderTarget(rend, TERRAIN::FOLIAGE::GENERAL::worldTex);

                    SDL_SetRenderDrawColor(rend, normalColor.r, normalColor.g, normalColor.b, normalColor.a);
                    SDL_RenderFillRect(rend, &drect);

                    SDL_SetRenderTarget(rend, nullptr);
                }
            }
        }
    }

}

// spawns the trees
void TERRAIN::FOLIAGE::FOREST::spawnTrees(int treesAmount) {

    // init vector for hitboxes
    static std::vector<SDL_Rect> treesHitbox {};
    treesHitbox.clear();

    for (int i = 0; i < treesAmount; i++) {

        if (forestTiles.empty()) return;
        int randomIndex = TOOLBOX::RANDOM::Int(0, forestTiles.size() - 1);

        // get width, height
        int width {}, height {};
        SDL_QueryTexture(GENERAL::textures.oak, nullptr, nullptr, &width, &height);

        // size, hitbox and collision detection
        SDL_Rect temp {
            forestTiles.at(randomIndex).x + TOOLBOX::RANDOM::Int(-1, 1),
            forestTiles.at(randomIndex).y + TOOLBOX::RANDOM::Int(-1, 1),
            width / 4,
            height / 4
        };

        SDL_Rect tempHitbox {
            temp.x - 5, temp.y - 5, temp.w + 10, temp.h + 10
        };

        bool skip {};
        for (const auto kk : treesHitbox) {
            if (TOOLBOX::COLLISION::checkHitboxCollision(tempHitbox, kk)) {
                skip = true;
            }
        }
        if (skip) continue;

        // set renderer
        SDL_Renderer* rend {SDL::WINDOW::rend};
        SDL_SetRenderTarget(rend, GENERAL::worldTex);

        // switch for random tree type
        if (TOOLBOX::RANDOM::Bool(0.5)) SDL_RenderCopy(rend, GENERAL::textures.oak, nullptr, &temp);
        else SDL_RenderCopy(rend, GENERAL::textures.spruce, nullptr, &temp);

        SDL_SetRenderTarget(rend, nullptr);

        // new vector entry
        treesHitbox.push_back(tempHitbox);
    }
}

void TERRAIN::FOLIAGE::FOREST::generate() {
    LOG::INFO("Starting Forest Generation");

    SDL_Renderer* rend {SDL::WINDOW::rend};

    // initializing world tex if not already happen
    LOG::INFO("Initialising World Tex");

    GENERAL::worldTex = SDL_CreateTexture(
        rend,
        SDL_PIXELFORMAT_RGBA8888,
        SDL_TEXTUREACCESS_TARGET,
        ADV_TERRAIN::mapSize.x * ADV_TERRAIN::tileSize,
        ADV_TERRAIN::mapSize.y * ADV_TERRAIN::tileSize);

    if (GENERAL::worldTex == nullptr) {
        std::string err = SDL_GetError();
        if (err.empty()) err = "Couldnt get error";

        LOG::INIT_ERR("Couldnt init world Tex: " + err);
        return;
    }

    // clear tex
    SDL_SetTextureBlendMode(GENERAL::worldTex, SDL_BLENDMODE_BLEND);

    SDL_SetRenderTarget(rend, GENERAL::worldTex);
    SDL_SetRenderDrawColor(rend, 0, 0, 0, 0);
    SDL_RenderClear(rend);

    SDL_SetRenderTarget(rend, nullptr);


    // clear all vectors
    forestTiles.clear();
    COTTON::cottonTiles.clear();
    GENERAL::isUsed.assign(ADV_TERRAIN::mapSize.x * ADV_TERRAIN::mapSize.y, false);

    // amount of forests
    for (int i = {}; i < spawnRate; i++) {

        // random position
        int x = static_cast<int>(TOOLBOX::RANDOM::Float(0.0f, static_cast<float>(ADV_TERRAIN::mapSize.x)));
        int y = static_cast<int>(TOOLBOX::RANDOM::Float(0.0f, static_cast<float>(ADV_TERRAIN::mapSize.y)));

        // draws floor
        LOCAL::drawTiles(20, glm::ivec2(x, y), (SDL_Color){ 0, 125, 0, 155 }, forestTiles);
    }

    LOG::INFO("Spawned Forests");
}

// |=====================|
// |    Cotton Fields    |
// |=====================|

void TERRAIN::FOLIAGE::COTTON::spawnCotton(int treesAmount) {

    // init vector for hitboxes
    static std::vector<SDL_Rect> treesHitbox {};
    treesHitbox.clear();

    for (int i = 0; i < treesAmount; i++) {

        if (cottonTiles.empty()) return;
        int randomIndex = TOOLBOX::RANDOM::Int(0, cottonTiles.size() - 1);

        // get width, height
        int width {}, height {};
        SDL_QueryTexture(GENERAL::textures.oak, nullptr, nullptr, &width, &height);

        // size, hitbox and collision detection
        SDL_Rect temp {
            cottonTiles.at(randomIndex).x + TOOLBOX::RANDOM::Int(-1, 1),
            cottonTiles.at(randomIndex).y + TOOLBOX::RANDOM::Int(-1, 1),
            width / 4,
            height / 4
        };

        SDL_Rect tempHitbox {
            temp.x - 5,
            temp.y - 5,
            temp.w + 10,
            temp.h + 10
        };

        bool skip {};
        for (const auto kk : treesHitbox) {
            if (TOOLBOX::COLLISION::checkHitboxCollision(tempHitbox, kk)) {
                skip = true;
            }
        }
        if (skip) continue;

        // set renderer
        SDL_Renderer* rend {SDL::WINDOW::rend};
        SDL_SetRenderTarget(rend, GENERAL::worldTex);

        // switch for random tree type
        SDL_RenderCopy(rend, GENERAL::textures.cotton, nullptr, &temp);

        SDL_SetRenderTarget(rend, nullptr);

        // new vector entry
        treesHitbox.push_back(tempHitbox);
    }
}

void TERRAIN::FOLIAGE::COTTON::generate() {

    LOG::INFO("Starting cotton Generation");

    for (int i = 0; i < spawnRate; i++) {

        // random position
        int x = static_cast<int>(TOOLBOX::RANDOM::Float(0.0f, static_cast<float>(ADV_TERRAIN::mapSize.x)));
        int y = static_cast<int>(TOOLBOX::RANDOM::Float(0.0f, static_cast<float>(ADV_TERRAIN::mapSize.y)));

        // draws floor
        LOCAL::drawTiles(14, glm::ivec2(x, y), (SDL_Color){ 220, 220, 220, 155 }, cottonTiles);
    }

    LOG::INFO("Done");
}

// |==================|
// |    Oil Fields    |
// |==================|

void TERRAIN::FOLIAGE::OIL::spawnOil(int treesAmount) {

    // init vector for hitboxes
    static std::vector<SDL_Rect> treesHitbox {};
    treesHitbox.clear();

    for (int i = 0; i < treesAmount; i++) {

        if (oilTiles.empty()) return;
        int randomIndex = TOOLBOX::RANDOM::Int(0, oilTiles.size() - 1);

        // get width, height
        int width {}, height {};
        SDL_QueryTexture(GENERAL::textures.oak, nullptr, nullptr, &width, &height);

        // size, hitbox and collision detection
        SDL_Rect temp {
            oilTiles.at(randomIndex).x + TOOLBOX::RANDOM::Int(-1, 1),
            oilTiles.at(randomIndex).y + TOOLBOX::RANDOM::Int(-1, 1),
            width / 6,
            height / 6
        };

        SDL_Rect tempHitbox {
            temp.x - 5, temp.y - 5, temp.w + 10, temp.h + 10
        };

        bool skip {};
        for (const auto kk : treesHitbox) {
            if (TOOLBOX::COLLISION::checkHitboxCollision(tempHitbox, kk)) {
                skip = true;
            }
        }
        if (skip) continue;

        // set renderer
        SDL_Renderer* rend {SDL::WINDOW::rend};
        SDL_SetRenderTarget(rend, GENERAL::worldTex);

        // switch for random tree type
        SDL_RenderCopy(rend, GENERAL::textures.oil, nullptr, &temp);

        SDL_SetRenderTarget(rend, nullptr);

        // new vector entry
        treesHitbox.push_back(tempHitbox);
    }
}

void TERRAIN::FOLIAGE::OIL::generate() {

    LOG::INFO("Starting oil Generation");

    for (int i = 0; i < spawnRate; i++) {

        // random position
        int x = static_cast<int>(TOOLBOX::RANDOM::Float(0.0f, static_cast<float>(ADV_TERRAIN::mapSize.x)));
        int y = static_cast<int>(TOOLBOX::RANDOM::Float(0.0f, static_cast<float>(ADV_TERRAIN::mapSize.y)));

        // draws floor
        LOCAL::drawTiles(8, glm::ivec2(x, y), (SDL_Color){ 40, 40, 40, 155 }, oilTiles);
    }

    LOG::INFO("Done");
}

// |===================|
// |    Stony Areas    |
// |===================|

void TERRAIN::FOLIAGE::STONE::spawnStone(int stoneAmount) {

    // init vector for hitboxes
    static std::vector<SDL_Rect> stoneHitbox {};
    stoneHitbox.clear();

    for (int i = 0; i < stoneAmount; i++) {

        if (stoneTiles.empty()) return;
        int randomIndex = TOOLBOX::RANDOM::Int(0, stoneTiles.size() - 1);

        // get width, height
        int width {}, height {};
        SDL_QueryTexture(GENERAL::textures.stone, nullptr, nullptr, &width, &height);

        // size, hitbox and collision detection
        SDL_Rect temp {
            stoneTiles.at(randomIndex).x + TOOLBOX::RANDOM::Int(-1, 1),
            stoneTiles.at(randomIndex).y + TOOLBOX::RANDOM::Int(-1, 1),
            width / 6,
            height / 6
        };

        SDL_Rect tempHitbox {
            temp.x - 5,
            temp.y - 5,
            temp.w + 10,
            temp.h + 10
        };

        bool skip {};
        for (auto& kk : stoneHitbox) {
            if (TOOLBOX::COLLISION::checkHitboxCollision(tempHitbox, kk)) {
                skip = true;
            }
        }
        if (skip) continue;

        // set renderer
        SDL_Renderer* rend {SDL::WINDOW::rend};
        SDL_SetRenderTarget(rend, GENERAL::worldTex);

        // switch for random tree type
        SDL_RenderCopy(rend, GENERAL::textures.stone, nullptr, &temp);

        SDL_SetRenderTarget(rend, nullptr);

        // new vector entry
        stoneHitbox.push_back(tempHitbox);
    }
}

void TERRAIN::FOLIAGE::STONE::spawnOnMountain() {
    for (const auto tiles : ADV_TERRAIN::mapTiles) {
        if (tiles.type != ADV_TERRAIN::TerrainType::LOW_MOUNTAIN) continue;
        SDL_Rect temp {tiles.rect};
        stoneTiles.push_back(temp);
    }
}

void TERRAIN::FOLIAGE::STONE::generate() {

    LOG::INFO("Starting stone generation");

    spawnOnMountain();

    for (int i = 0; i < spawnRate; i++) {

        glm::ivec2 pos {
            TOOLBOX::RANDOM::Int(0, ADV_TERRAIN::mapSize.x - 1),
            TOOLBOX::RANDOM::Int(0, ADV_TERRAIN::mapSize.y - 1),
        };

        LOCAL::drawTiles(14, pos, (SDL_Color){255,125,125,125}, stoneTiles);
    }

    LOG::INFO("Done");
}

// |==================|
// |    Run at end    |
// |==================|

void TERRAIN::FOLIAGE::GENERAL::drawIcons() {
    LOG::INFO("Starting loading icons");

    // spawn icons
    COTTON::spawnCotton(TOOLBOX::RANDOM::Int(60, 100) * COTTON::spawnRate);
    FOREST::spawnTrees(TOOLBOX::RANDOM::Int(60, 100) * FOREST::spawnRate);
    OIL::spawnOil(TOOLBOX::RANDOM::Int(60, 100) * OIL::spawnRate);
    STONE::spawnStone(TOOLBOX::RANDOM::Int(60, 100) * STONE::spawnRate);

    LOG::INFO("Done");
}

void TERRAIN::FOLIAGE::GENERAL::fuseMap() {
    SDL_Renderer* rend {SDL::WINDOW::rend};

    // make drect
    static SDL_Rect drect {};
    SDL_QueryTexture(worldTex, nullptr, nullptr, &drect.w, &drect.h);

    // render texture
    SDL_SetRenderTarget(rend, ADV_TERRAIN::mapTexture);
    SDL_RenderCopy(rend, worldTex, nullptr, &drect);
    SDL_SetRenderTarget(rend, nullptr);

    SDL_DestroyTexture(worldTex);
}
