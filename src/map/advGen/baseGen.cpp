//
// Created by tobias on 21.11.26.
//

#include "../../header/map/advTerrain.hpp"
#include "../../header/dev/debugLogging.hpp"
#include "../../header/misc/generalClasses.hpp"
#include "../../header/toolbox/randomGen.hpp"

// render water tiles (helper)
void ADV_TERRAIN::drawTiles(const TileColor& color, int index, int border) {
    SDL_Renderer* rend {MAIN::WINDOW::rend};

    // draw
    SDL_SetRenderDrawBlendMode(rend, SDL_BLENDMODE_BLEND);
    SDL_SetRenderTarget(rend, mapTexture);

    SDL_SetRenderDrawColor(rend,
        color.fill.r,
        color.fill.g,
        color.fill.b,
        color.fill.a);

    SDL_RenderFillRect(rend, &mapTiles[index].rect);

    SDL_SetRenderDrawColor(rend,
        color.border.r,
        color.border.g,
        color.border.b,
        color.border.a);

    for (int a {}; a < border; a++) {
        SDL_Rect drect = {
            mapTiles[index].rect.x + a,
            mapTiles[index].rect.y + a,
            mapTiles[index].rect.w - (a * 2),
            mapTiles[index].rect.h - (a * 2),
        };

        SDL_RenderDrawRect(rend, &drect);
    }
}

int ADV_TERRAIN::BASE::createTexture() {
    SDL_Renderer* rend {MAIN::WINDOW::rend};

    mapTexture = SDL_CreateTexture(
        rend,
        SDL_PIXELFORMAT_RGBA8888,
        SDL_TEXTUREACCESS_TARGET,
        mapSize.x * tileSize,
        mapSize.y * tileSize);

    if (mapTexture == nullptr) {
        std::string err = SDL_GetError();
        if (err.empty()) err = "couldnt get sdl err";
        LOG::ERR("couldnt create base texture " + err);
        return -1;
    }

    SDL_SetRenderTarget(rend, mapTexture);
    SDL_SetRenderDrawColor(rend, 0, 0, 0, 255);
    SDL_RenderClear(rend);
    SDL_SetRenderTarget(rend, nullptr);

    SDL_QueryTexture(
        mapTexture,
        nullptr,
        nullptr,
        &sizeOfMapTexture.x,
        &sizeOfMapTexture.y
        );

    LOG::INFO("Generated tex");

    return 0;
}

// generate a slight noise for a tile color
ADV_TERRAIN::TileColor ADV_TERRAIN::randTileColor(
    const TileColor &original,
    const int8_t min,
    const int8_t max) {

    // gen noise
    const int rand = TOOLBOX::RANDOM::Int(min, max);

    TileColor temp {original};

    // apply randomnes
    temp.fill.r += rand;
    temp.fill.g += rand;
    temp.fill.b += rand;

    temp.border.r += rand;
    temp.border.g += rand;
    temp.border.b += rand;

    return temp;
}

// step 1: make base layer
// step 2: generate bodys of water with shoreline
// step 3: generate mountains and deserts

/// step 1:
void ADV_TERRAIN::BASE::createBaseLayer() {
    LOG::INFO("starting base layer generation");

    // seed
    seed = TOOLBOX::RANDOM::Int(-99999, 99999);
    LOG::INFO("seed: " + std::to_string(seed));

    // heightmap
    const glm::ivec2 axisSeed {
        seed,
        static_cast<float>(seed) * 1.5
    };
    LOG::INFO("loading base layer");

    for (int y {}; y < mapSize.y; y++) {
        for (int x {}; x < mapSize.x; x++) {

            const float noise = glm::perlin(glm::vec2(
                static_cast<float>(x + axisSeed.x) * perlinNoiseScale,
                static_cast<float>(y + axisSeed.y) * perlinNoiseScale));

            TerrainTile_Def tile {};

            tile.rect = {
                x * tileSize,
                y * tileSize,
                tileSize,
                tileSize
            };

            if (noise > -0.35f) tile.type = TerrainType::GRASS;
            else tile.type = TerrainType::TAIGA;

            mapTiles.push_back(tile);
        }
    }

    LOG::INFO("done loading base layer");
    LOG::INFO("starting drawing");

    // init tex
    if (createTexture() != 0) {
        LOG::ERR("err in creating texture aborting");
        exit(-1);
    }

    // draw to tex
    SDL_Renderer* rend {MAIN::WINDOW::rend};
    SDL_SetRenderTarget(rend, mapTexture);

    for (int y {}; y < mapSize.y; y++) {
        for (int x {}; x < mapSize.x; x++) {
            int index = x + y * mapSize.x;

            switch (mapTiles[index].type) {
                case TerrainType::GRASS : drawTiles(color.grass, index); break;
                case TerrainType::TAIGA : drawTiles(color.taiga, index); break;
                default: break;
            }
        }
    }

    SDL_SetRenderTarget(rend, nullptr);
    LOG::INFO("Done drawing");

    LOG::DEBUG("size of mapTiles: " + std::to_string(mapTiles.size()));
}