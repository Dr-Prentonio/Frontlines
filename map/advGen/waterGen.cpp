//
// Created by tobias on 23.11.26.
//

#include "../../header/map/advTerrain.hpp"
#include "../../header/toolbox/randomGen.hpp"
#include "../../header/dev/debugLogging.hpp"

#include <glm/gtc/noise.hpp>

#include "../../header/toolbox/collision.hpp"

// step dos
// make lakes
void ADV_TERRAIN::WATER::LAKE::createLake() {
    LOG::INFO("starting lake gen");

    for (int i {}; i < amountOfLakes; i++) {

        glm::ivec2 pos = {};

        while (true) {
            pos = {
                TOOLBOX::RANDOM::Int(0, mapSize.x - 1),
                TOOLBOX::RANDOM::Int(0, mapSize.y - 1)
            };

            int index {pos.x + pos.y * mapSize.x};

            if (mapTiles[index].type != TerrainType::DESERT) break;
        }

        // size of lake
        const int size {
            static_cast<int>(sizeOfLake * TOOLBOX::RANDOM::Float(randomizedSize.x, randomizedSize.y)),
        };

        const float shoreline {shorelineWidth * TOOLBOX::RANDOM::Float(shorelineMultiplier.x, shorelineMultiplier.y)};
        const float shallowWater {shallowWaterWidth * TOOLBOX::RANDOM::Float(shallowWaterMultiplier.x, shallowWaterMultiplier.y)};

        // shoreline color (random)
        TileColor beach {color.shore};

        bool gravelBeach {false};

        if (TOOLBOX::RANDOM::Bool(0.8)) {
            beach = color.gravel;
            gravelBeach = true;
        }

        int sizeOffset {20};

        // perlin loop
        for (int y = -(size + sizeOffset); y < size + sizeOffset; y++) {
            for (int x = -(size + sizeOffset); x < size + sizeOffset; x++) {

                // calc the circle
                float squared {
                    static_cast<float>(x * x) * offset.x +
                        static_cast<float>(y * y) * offset.y
                };

                float sqrt {std::sqrt(squared)};
                if (sqrt > size) continue;

                glm::vec2 noiseCords {
                    pos.x + x,
                    pos.y + y
                };

                // seed
                static const glm::vec2 seedOffset {seed, static_cast<float>(seed) * 1.5f};

                // perlin noise gen
                float noise = glm::perlin(seedOffset + noiseCords * perlinScale);
                float radius {size + noise * smoothness};

                // deep water
                if (sqrt <= radius - shallowWater - 6) {
                    // safety
                    if (TOOLBOX::COLLISION::tileOutOfBounds(noiseCords)) continue;

                    glm::ivec2 plok {noiseCords};
                    int index {plok.x + plok.y * mapSize.x};


                    mapTiles[index].type = TerrainType::DEEP_SEA;
                    drawTiles(color.deepSea, index);

                    continue;
                }

                // shalow sea
                if (sqrt <= radius - shoreline - 4) {
                    if (TOOLBOX::COLLISION::tileOutOfBounds(noiseCords)) continue;

                    glm::ivec2 plok {noiseCords};
                    int index {plok.x + plok.y * mapSize.x};

                    if (mapTiles[index].type == TerrainType::DEEP_SEA) continue;

                    mapTiles[index].type = TerrainType::SEA;
                    drawTiles(color.sea, index);

                    continue;
                }

                // shore
                if (sqrt <= radius - 2) {
                    if (TOOLBOX::COLLISION::tileOutOfBounds(noiseCords)) continue;

                    glm::ivec2 plok {noiseCords};
                    int index {plok.x + plok.y * mapSize.x};

                    if (mapTiles[index].type == TerrainType::DEEP_SEA or
                        mapTiles[index].type == TerrainType::SEA) continue;

                    mapTiles[index].type = TerrainType::SHORE;

                    TileColor temp {beach};

                    if (gravelBeach) {
                        temp = randTileColor(beach, -15, 15);
                    }

                    drawTiles(temp, index);
                }
            }
        }
    }
    LOG::INFO("finished lake gen");
}

// make oceans
void ADV_TERRAIN::WATER::OCEAN::createOceans() {
    LOG::INFO("starting ocean gen");

    for (int i {}; i < amountOfOceans; i++) {

        glm::ivec2 originalPos {};

        while (true) {
            originalPos = {
                TOOLBOX::RANDOM::Int(0, mapSize.x - 1),
                TOOLBOX::RANDOM::Int(0, mapSize.y - 1)
            };

            int index {originalPos.x + originalPos.y * mapSize.x};

            if (mapTiles[index].type != TerrainType::DESERT) break;
        }

        for (int a {}; a < 6; a++) {

            glm::ivec2 pos {
                originalPos.x + TOOLBOX::RANDOM::Int(-75, 75),
                originalPos.y + TOOLBOX::RANDOM::Int(-75, 75)
            };

            // size
            const int size {
                static_cast<int>(sizeOfOcean * TOOLBOX::RANDOM::Float(randomizedSize.x, randomizedSize.y)),
            };

            const float shoreline {shorelineWidth * TOOLBOX::RANDOM::Float(shorelineMultiplier.x, shorelineMultiplier.y)};
            const float shallowWater { shallowWaterWidth * TOOLBOX::RANDOM::Float(shallowWaterMultiplier.x, shallowWaterMultiplier.y)};

            const glm::vec2 offset {
                TOOLBOX::RANDOM::Float(randOffset.x, randOffset.y),
                TOOLBOX::RANDOM::Float(randOffset.x, randOffset.y)
            };

            int sizeOffset {90};

            // perlin loop
            for (int y = -(size + sizeOffset); y < size + sizeOffset; y++) {
                for (int x = -(size + sizeOffset); x < size + sizeOffset; x++) {

                    //  calc the circle
                    float squared {
                        static_cast<float>(x * x) * offset.x +
                            static_cast<float>(y * y) * offset.y
                    };

                    float sqrt {std::sqrt(squared)};
                    if (sqrt > size) continue;

                    glm::vec2 noiseCords {
                        pos.x + x,
                        pos.y + y
                    };

                    // seed
                    static const glm::vec2 seedOffset {seed, static_cast<float>(seed) * 1.5f};

                    // perlin noise gen
                    float noise = glm::perlin(seedOffset + noiseCords * perlinScale);
                    float radius {size + noise * smoothness};

                    // deep water
                    if (sqrt <= radius - shallowWater - 5) {
                        // safety
                        if (TOOLBOX::COLLISION::tileOutOfBounds(noiseCords)) continue;

                        glm::ivec2 plok {noiseCords};
                        int index {plok.x + plok.y * mapSize.x};

                        mapTiles[index].type = TerrainType::DEEP_SEA;
                        drawTiles(color.deepSea, index);
                    }

                    // shalow sea
                    else if (sqrt <= radius - shoreline - 5) {
                        if (TOOLBOX::COLLISION::tileOutOfBounds(noiseCords)) continue;

                        glm::ivec2 plok {noiseCords};
                        int index {plok.x + plok.y * mapSize.x};

                        if (mapTiles[index].type == TerrainType::DEEP_SEA) continue;

                        mapTiles[index].type = TerrainType::SEA;
                        drawTiles(color.sea, index);
                    }

                    // shore
                    else if (sqrt <= radius - 5) {
                        if (TOOLBOX::COLLISION::tileOutOfBounds(noiseCords)) continue;

                        glm::ivec2 plok {noiseCords};
                        int index {plok.x + plok.y * mapSize.x};

                        if (mapTiles[index].type == TerrainType::DEEP_SEA or
                            mapTiles[index].type == TerrainType::SEA) continue;

                        mapTiles[index].type = TerrainType::SHORE;
                        drawTiles(color.shore, index);
                    }
                }
            }
        }
    }
    LOG::INFO("finished ocean gen");
}