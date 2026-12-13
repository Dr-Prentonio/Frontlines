//
// Created by tobias on 25.11.26.
//

#include "../../header/terrain/advTerrain.hpp"
#include "../../header/debugLogging.hpp"
#include "../../header/toolbox/randomGen.hpp"
#include "../../header/toolbox/collision.hpp"

#include <glm/gtc/noise.hpp>

void ADV_TERRAIN::MOUNTAIN::createMountains() {
    LOG::INFO("starting mountain creation");

    // if index points to a water or shore tile it returns true
    auto onSeaTile = [](int index) {
        if (mapTiles[index].type == TerrainType::DEEP_SEA or
            mapTiles[index].type == TerrainType::SEA or
            mapTiles[index].type == TerrainType::SHORE) {

            return true;
        }

        return false;
    };

    for (int i {}; i < amountOfMountains; i++) {

        glm::ivec2 originalPos {};

        while (true) {
            originalPos = {
                TOOLBOX::RANDOM::Int(0, mapSize.x - 1),
                TOOLBOX::RANDOM::Int(0, mapSize.y - 1)
            };

            int index {originalPos.x + originalPos.y * mapSize.x};

            if (!onSeaTile(index)) break;
        }

        for (int a {}; a < 6; a++) {

            // reset label, if any tile lands on a not allowed tile then reset to this point
            reset:

            glm::ivec2 pos {
                originalPos.x + TOOLBOX::RANDOM::Int(-75, 75),
                originalPos.y + TOOLBOX::RANDOM::Int(-75, 75)
            };

            // size with random offset
            const int size {
                static_cast<int>(sizeOfMountains *
                    TOOLBOX::RANDOM::Float(randomizedSize.x, randomizedSize.y)),
            };

            const float lowMountain {shorelineWidth * TOOLBOX::RANDOM::Float(shorelineMultiplier.x, shorelineMultiplier.y)};
            const float highMountain { shallowWaterWidth * TOOLBOX::RANDOM::Float(shallowWaterMultiplier.x, shallowWaterMultiplier.y)};

            const glm::vec2 offset {
                TOOLBOX::RANDOM::Float(randOffset.x, randOffset.y),
                TOOLBOX::RANDOM::Float(randOffset.x, randOffset.y)
            };

            static constexpr int sizeOffset {90};
            static const int newSize {size + sizeOffset};

            bool isAllowed {false};

            // TODO: add a detection for the mountain (draw a cube the size of the mountain and if only one tile has collision with water -> reset)
            while (isAllowed) {
                for (int y = -newSize; y < newSize; y++) {
                    for (int x = -newSize; x < newSize; x++) {

                        const int index {(pos.x + x) + (pos.y + y) * mapSize.x};

                        if (mapTiles[index].type == TerrainType::DEEP_SEA or
                            mapTiles[index].type == TerrainType::SEA or
                            mapTiles[index].type == TerrainType::SHORE) {

                            isAllowed = true;
                            break;
                            }
                    }

                    if (isAllowed) break;
                }

                if (isAllowed) break;

                while (true) {
                    pos = {
                        TOOLBOX::RANDOM::Int(0, mapSize.x - 1),
                        TOOLBOX::RANDOM::Int(0, mapSize.y - 1)
                    };

                    int index {originalPos.x + originalPos.y * mapSize.x};

                    if (!onSeaTile(index)) break;
                }
            }

            // perlin loop
            for (int y = -newSize; y < newSize; y++) {
                for (int x = -newSize; x < newSize; x++) {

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

                    // snow
                    if (sqrt <= radius - highMountain - 20) {
                        // safety
                        if (TOOLBOX::COLLISION::tileOutOfBounds(noiseCords)) continue;

                        glm::ivec2 plok {noiseCords};
                        int index {plok.x + plok.y * mapSize.x};

                        if (onSeaTile(index)) continue;

                        mapTiles[index].type = TerrainType::SNOW;
                        drawTiles(color.snow, index);
                    }

                    // high mountain
                    else if (sqrt <= radius - lowMountain - 10) {
                        if (TOOLBOX::COLLISION::tileOutOfBounds(noiseCords)) continue;

                        glm::ivec2 plok {noiseCords};
                        int index {plok.x + plok.y * mapSize.x};

                        if (mapTiles[index].type == TerrainType::SNOW or onSeaTile(index)) continue;

                        mapTiles[index].type = TerrainType::HIGH_MOUNTAIN;
                        drawTiles(color.highMountain, index);
                    }

                    // low mountain
                    else if (sqrt <= radius - 5) {
                        if (TOOLBOX::COLLISION::tileOutOfBounds(noiseCords)) continue;

                        glm::ivec2 plok {noiseCords};
                        int index {plok.x + plok.y * mapSize.x};

                        if (mapTiles[index].type == TerrainType::SNOW or
                            mapTiles[index].type == TerrainType::HIGH_MOUNTAIN or
                            onSeaTile(index)) continue;

                        mapTiles[index].type = TerrainType::LOW_MOUNTAIN;
                        drawTiles(color.lowMountain, index);
                    }
                }
            }
        }
    }

    LOG::INFO("done creating mountains");
}
