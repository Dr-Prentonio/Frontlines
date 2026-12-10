// 09.10.2026

#ifndef STRATEGIE_GAME_GENERALCLASSES_HPP
#define STRATEGIE_GAME_GENERALCLASSES_HPP

#include <chrono>
#include <fstream>

#include "buildingsClasses.hpp"
#include "UIClasses.hpp"

namespace ch = std::chrono;

#include "glm/glm.hpp"
#include "glm/gtc/noise.hpp"

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>

// SDL2
namespace SDL {
    // if in dev settings is selected a static
    // texture will be loaded
    inline bool useStaticMaps {};

    namespace WINDOW {

        inline SDL_Renderer* rend {};
        inline SDL_Window* win {};

        inline const glm::ivec2 scale {1920, 1080};
        inline const char* title {"Strategie Game"};

        inline SDL_Surface* icon {};

        int init();
    }

    namespace MAIN {

        // delta time in seconds
        inline float deltaTime {};

        // funcs
        void draw(SDL_Event &e);
        void input(SDL_Event &e);

        // initialization funcs for
        // diffrent bs
        namespace INIT {
            void terrain();
            void subTerrain();
            void lod();

            int buildings();
            int ui();

            inline uint32_t totalTime {};
        }
    }
}

// player
// this ONLY stores values no functions
namespace PLAYER {

    // Resources and factorys
    struct Resources_Def {
        int wood       {100}; // 100
        int stone      {100}; // 100
        int clothes    {};
        int steel      {100}; // 100
        int oil        {};
        int weapons    {50};
    };

    // factorys take 75 citizen
    struct Factory_Def {
        uint32_t clothesFactorys  {};
        uint32_t steelFactorys    {};
        uint32_t oilFactorys      {};
        uint32_t woodFactorys     {};
        uint32_t stoneFactorys    {};
        uint32_t weaponFactorys   {};
    };

    // citys give 400 citizen
    struct Citizen_Def {
        uint32_t citysTotal   {};
        uint32_t citizen      {1000};
    };

    struct Military_Def {
        int troops              {5000};
        uint32_t militaryCamps  {};
    };

    struct OwnedTiles {

        glm::ivec2 pos {}; // pos in world cords

        // very important if a wrong number is passed
        // the whole game might crash
        int worldIndex {}; // index of the same tiles (map, layer)

        // if its either an country tile or
        // an water tile
        bool topBlocked     {};
        bool bottomBlocked  {};
        bool leftBlocked    {};
        bool rightBlocked   {};

        bool fullBoxed {};
    };

    inline Citizen_Def citizen      {};
    inline Factory_Def factorys     {};
    inline Resources_Def resources  {};
    inline Military_Def military    {};

    inline SDL_Rect camOffset {};
    inline float zoom {1};
    inline float targetZoom {1};

    // if touches map border and cant move anymore
    inline bool touchesBorderRight {};
    inline bool touchesBorderLeft {};
    inline bool touchesBorderTop {};
    inline bool touchesBorderBottom {};

    inline bool playerOwnsAKingdom {};

    // update player tiles in progress
    inline std::vector<OwnedTiles> playerTiles {};
}

// definition of the firste few colors
#define Red         (SDL_Color){245, 0, 0, 125};
#define Red_Border  (SDL_Color){245, 200, 200, 125};
#define Clear       (SDL_Color){0, 0, 0, 0};

// territory asignment
namespace TERRITORY {
    struct territoryTile {
        SDL_Rect rect {};  // size and pos of the tile
        SDL_Color color = Clear;    // color of the field
        int ownerID {};    // the owner of this field
    };

    inline std::vector<territoryTile> layer {};
    inline SDL_Texture* layerTexture {};

    inline bool mouseClick {};

    void setupLayer();
    void updateTerritory();
    void expandTerritory();
    void toolTip();
    void spawnTerritory(glm::vec2 pos, int size);
    void updateLayer(float deltaTime);
}

namespace MINING {
    void mouseClick();
}


#endif //STRATEGIE_GAME_GENERALCLASSES_HPP
