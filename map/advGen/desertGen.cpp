//
// Created by tobias on 23.11.26.
//

#include "../../header/terrain/advTerrain.hpp"
#include "../../header/generalFuncs.hpp"

void ADV_TERRAIN::DESERT::createDeserts() {
    LOG::INFO("starting desert generation");

    for (int i {}; i < amountOfDeserts; i++) {

        glm::ivec2 originalPos {};

        while (true) {
            originalPos = {
                TOOLBOX::RANDOM::Int(0, mapSize.x - 1),
                TOOLBOX::RANDOM::Int(0, mapSize.y - 1)
            };

            int index {originalPos.x + originalPos.y * mapSize.x};

            if (mapTiles[index].type != TerrainType::DEEP_SEA or
                mapTiles[index].type != TerrainType::SEA or
                mapTiles[index].type != TerrainType::SHORE) {

                break;
                }
        }

        for (int a {}; a < 6; a++) {

            const glm::ivec2 pos = {
                originalPos.x + TOOLBOX::RANDOM::Int(-75, 75),
                originalPos.y + TOOLBOX::RANDOM::Int(-75, 75)
            };

            // size of lake
            const int size {
                static_cast<int>(sizeOfDesert * TOOLBOX::RANDOM::Float(randomizedSize.x, randomizedSize.y)),
            };

            // perlin loop
            for (int y = -size; y < size; y++) {
                for (int x = -size; x < size; x++) {

                    // calc the circle
                    float squared {
                        static_cast<float>(x * x) +
                            static_cast<float>(y * y)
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
                    if (sqrt <= radius) {
                        // safety
                        if (TOOLBOX::tileOutOfBounds(noiseCords)) continue;

                        glm::ivec2 plok {noiseCords};
                        int index {plok.x + plok.y * mapSize.x};

                        mapTiles[index].type = TerrainType::DESERT;
                        drawTiles(color.shore, index);
                    }
                }
            }
        }
    }
    LOG::INFO("finished desert generation");
}