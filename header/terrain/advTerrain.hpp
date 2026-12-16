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
    inline glm::ivec2 mapSize       {}; // amount of tiles
    inline int tileSize             {}; // size of tile both for x and y (suppose to be square)
    inline float genericZoom        {}; // this is used to zoom out of the map so that 1.0f player zoom isnt the original tiles size
    inline float perlinNoiseScale   {}; // scale of perlin noise for terrain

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
            inline int amountOfLakes    {}; // value for amount of body of water
            inline int sizeOfLake       {}; // size of the body of waters (roughly)

            // shape
            inline float perlinScale        {}; // scale of perlin for water bodys
            inline float smoothness         {}; // sets the smoothness of the edges (for perlin)
            inline glm::vec2 offset         {}; // gets * with the sqrt of the body of water
            inline glm::vec2 randomizedSize {}; // slightly randomized size of body

            // shore
            inline int shorelineWidth               {}; // gets subtracted from radius of circle
            inline glm::vec2 shorelineMultiplier    {}; // multiplier to the width of the beach

            // shallow water
            inline int shallowWaterWidth            {}; // gets subtracted from radius of circle
            inline glm::vec2 shallowWaterMultiplier {}; // multiplier to the width of the beach

            void createLake();
        }

        // water settings (for oceans)
        namespace OCEAN {

            // general
            inline int amountOfOceans {};               // value for amount of body of water
            inline int sizeOfOcean {};                 // size of the body of waters (roughly)

            // shape
            inline float perlinScale {};      // scale of perlin for water bodys
            inline float smoothness {};              // sets the smoothness of the edges (for perlin)
            inline glm::vec2 randOffset {};  // settings for random ratio
            inline glm::vec2 randomizedSize {}; // slightly randomized size of body

            // shore
            inline int shorelineWidth {};               // gets subtracted from radius of circle
            inline glm::vec2 shorelineMultiplier {}; // multiplier to the width of the beach

            // shallow water
            inline int shallowWaterWidth {};           // gets subtracted from radius of circle
            inline glm::vec2 shallowWaterMultiplier {}; // multiplier to the width of the beach

            void createOceans();
        }
    }

    namespace DESERT {

        // general
        inline int amountOfDeserts {};               // value for amount of body of water
        inline int sizeOfDesert {};                 // size of the body of waters (roughly)

        // shape
        inline float perlinScale {};      // scale of perlin for water bodys
        inline float smoothness {};              // sets the smoothness of the edges (for perlin)
        inline glm::vec2 randOffset {};  // settings for random ratio
        inline glm::vec2 randomizedSize {}; // slightly randomized size of body

        void createDeserts();
    }

    // TODO: copy paste mistake, rename the variables
    namespace MOUNTAIN {

        // general
        inline int amountOfMountains {};               // value for amount of body of water
        inline int sizeOfMountains {};                 // size of the body of waters (roughly)

        // shape
        inline float perlinScale {};      // scale of perlin for water bodys
        inline float smoothness {};              // sets the smoothness of the edges (for perlin)
        inline glm::vec2 randOffset {};  // settings for random ratio
        inline glm::vec2 randomizedSize {}; // slightly randomized size of body

        // shore
        inline int shorelineWidth {};               // gets subtracted from radius of circle
        inline glm::vec2 shorelineMultiplier {}; // multiplier to the width of the beach

        // shallow water
        inline int shallowWaterWidth {};           // gets subtracted from radius of circle
        inline glm::vec2 shallowWaterMultiplier {}; // multiplier to the width of the beach

        void createMountains();
    }
}

#endif //STRATEGIE_GAME_ADVTERRAIN_HPP
