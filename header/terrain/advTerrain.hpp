//
// Created by tobias on 21.11.26.
//

#ifndef STRATEGIE_GAME_ADVTERRAIN_HPP
#define STRATEGIE_GAME_ADVTERRAIN_HPP

#include <glm/glm.hpp>
#include <SDL2/SDL.h>

// advanced terrain is the newer 2.0 version of the terrain
// old terrain generation can be found in terrainClasses.hpp and
// map/terrainFuncs.cpp.bak

namespace ADV_TERRAIN {

    // terrain settings
    constexpr glm::ivec2 mapSize {1024, 512}; // amount of tiles
    constexpr int tileSize {32}; // size of tile both for x and y (suppose to be square)
    constexpr float genericZoom {0.1f}; // this is used to zoom out of the map so that 1.0f player zoom isnt the original tiles size
    constexpr float perlinNoiseScale {0.04f}; // scale of perlin noise for terrain

    // var
    inline int seed;

    struct TileColor {
        SDL_Color fill {};
        SDL_Color border {};
    };

    // fill colors of the rects
    struct Colors {
        // var name for color            red | green | blue | alpha
        // deep sea
        const TileColor deepSea {
            {0, 0, 125, 255},
            {0, 0, 100, 255}
        };

        // shallow water
        const TileColor sea {
            {0, 0, 200, 255},
            {0, 0, 175, 255}
        };

        // sandy shore
        const TileColor shore {
            {234,190,117, 255},
            {209,165,92, 255}
        };

        // gravel shore
        const TileColor gravel {
            {145, 142, 136, 255},
            {120, 117, 111, 255}
        };

        // default grass
        const TileColor grass {
            {0, 200, 0, 255},
            {0, 175, 0, 255}
        };

        // default desert
        const TileColor desert {
            {237, 201, 175, 255},
            {212, 176, 150, 255}
        };

        // taiga
        const TileColor taiga {
            {0, 150, 0, 255},
            {0, 125, 0, 255}
        };

        // low mountain
        const TileColor lowMountain {
            {100, 100, 100, 255},
            {75, 75, 75, 255}
        };

        // high mountain
        const TileColor highMountain {
            {75, 75, 75, 255},
            {50, 50, 50, 255}
        };

        // snowy peak
        const TileColor snow {
            {220, 220, 220, 255},
            {195, 195, 195, 255}
        };
    };

    inline Colors color {};

    // important terrain thingies
    enum class TerrainType {
        DEEP_SEA,
        SEA,
        SHORE,
        GRASS,
        DESERT,
        TAIGA,
        LOW_MOUNTAIN,
        HIGH_MOUNTAIN,
        SNOW
    };

    struct TerrainTile_Def {
        SDL_Rect rect       {};
        TerrainType type    {};
    };

    // very important
    inline std::vector<TerrainTile_Def> mapTiles {}; // map vector

    inline glm::ivec2 sizeOfMapTexture {};
    inline SDL_Texture* mapTexture {};
    inline SDL_Texture* minimapTexture {};

    TileColor randTileColor(const TileColor &original, int8_t min, int8_t max);
    void drawTiles(const TileColor& color, int index, int border = 3);

    // funcs
    namespace BASE {
        void createBaseLayer();
        int createTexture();
    }

    namespace WATER {

        // water settings (for lakes)
        namespace LAKE {

            // general
            constexpr int amountOfLakes {20};               // value for amount of body of water
            constexpr int sizeOfLake {25};                 // size of the body of waters (roughly)

            // shape
            constexpr float perlinScale {0.075f};      // scale of perlin for water bodys
            constexpr float smoothness {8.5f};              // sets the smoothness of the edges (for perlin)
            constexpr glm::vec2 offset {0.85f, 1.15f};  // gets * with the sqrt of the body of water
            constexpr glm::vec2 randomizedSize {0.8f, 1.2f}; // slightly randomized size of body

            // shore
            constexpr int shorelineWidth {5};               // gets subtracted from radius of circle
            constexpr glm::vec2 shorelineMultiplier {0.8f, 1.2f}; // multiplier to the width of the beach

            // shallow water
            constexpr int shallowWaterWidth {10};           // gets subtracted from radius of circle
            constexpr glm::vec2 shallowWaterMultiplier {0.8f, 1.2f}; // multiplier to the width of the beach

            void createLake();
        }

        // water settings (for oceans)
        namespace OCEAN {

            // general
            constexpr int amountOfOceans {3};               // value for amount of body of water
            constexpr int sizeOfOcean {85};                 // size of the body of waters (roughly)

            // shape
            constexpr float perlinScale {0.055f};      // scale of perlin for water bodys
            constexpr float smoothness {10.5f};              // sets the smoothness of the edges (for perlin)
            constexpr glm::vec2 randOffset {0.2f, 1.8f};  // settings for random ratio
            constexpr glm::vec2 randomizedSize {0.8f, 1.5f}; // slightly randomized size of body

            // shore
            constexpr int shorelineWidth {6};               // gets subtracted from radius of circle
            constexpr glm::vec2 shorelineMultiplier {1.0f, 1.2f}; // multiplier to the width of the beach

            // shallow water
            constexpr int shallowWaterWidth {15};           // gets subtracted from radius of circle
            constexpr glm::vec2 shallowWaterMultiplier {0.8f, 1.2f}; // multiplier to the width of the beach

            void createOceans();
        }
    }

    namespace DESERT {

        // general
        constexpr int amountOfDeserts {2};               // value for amount of body of water
        constexpr int sizeOfDesert {60};                 // size of the body of waters (roughly)

        // shape
        constexpr float perlinScale {0.08f};      // scale of perlin for water bodys
        constexpr float smoothness {10.5f};              // sets the smoothness of the edges (for perlin)
        constexpr glm::vec2 randOffset {0.3f, 1.8f};  // settings for random ratio
        constexpr glm::vec2 randomizedSize {1.0f, 1.3f}; // slightly randomized size of body

        void createDeserts();
    }

    namespace MOUNTAIN {

        // general
        constexpr int amountOfMountains {2};               // value for amount of body of water
        constexpr int sizeOfMountains {40};                 // size of the body of waters (roughly)

        // shape
        constexpr float perlinScale {0.055f};      // scale of perlin for water bodys
        constexpr float smoothness {10.5f};              // sets the smoothness of the edges (for perlin)
        constexpr glm::vec2 randOffset {0.2f, 1.8f};  // settings for random ratio
        constexpr glm::vec2 randomizedSize {0.8f, 1.5f}; // slightly randomized size of body

        // shore
        constexpr int shorelineWidth {6};               // gets subtracted from radius of circle
        constexpr glm::vec2 shorelineMultiplier {1.0f, 1.2f}; // multiplier to the width of the beach

        // shallow water
        constexpr int shallowWaterWidth {15};           // gets subtracted from radius of circle
        constexpr glm::vec2 shallowWaterMultiplier {0.8f, 1.2f}; // multiplier to the width of the beach

        void createMountains();
    }
}

#endif //STRATEGIE_GAME_ADVTERRAIN_HPP
