//
// Created by Tobias on 12.12.26.
//

#ifndef STRATEGIE_GAME_PLAYERHEADER_H
#define STRATEGIE_GAME_PLAYERHEADER_H

#include <SDL2/SDL.h>
#include <glm/glm.hpp>

// player
// this ONLY stores values no functions
namespace PLAYER {

    // Resources and factorys
    struct Resources_Def {
        int wood     {}; // 100
        int stone    {}; // 100
        int clothes  {};
        int steel    {}; // 100
        int oil      {};
        int weapons  {}; // 50
        int money    {};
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
        uint32_t docks {};
    };

    // TODO: fix wasted padding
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

#endif //STRATEGIE_GAME_PLAYERHEADER_H
