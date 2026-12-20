//
// Created by tobias on 16.10.26.
//

#ifndef STRATEGIE_GAME_BUILDINGS_HPP
#define STRATEGIE_GAME_BUILDINGS_HPP

#include <vector>
#include <SDL2/SDL.h>

#include "playerHeader.hpp"

#include "glm/glm.hpp"





namespace BUILDING {

    // which building is selected in the build menu
    inline int uiBuildingIndex {};

    struct BuildingCosts_Def {
        int wood, stone, steel, money;
    };

    // Transforms building costs into player resources
    PLAYER::Resources_Def costsTransform(BuildingCosts_Def cost);

    // compares the cost to the player res
    // true if enough resources
    bool comparePlayerRes(BuildingCosts_Def cost);
}





namespace BUILDING::FACTORY {

    // individual cost for the factorys
    struct Costs {
        BuildingCosts_Def woodFac       {};
        BuildingCosts_Def stoneFac      {};
        BuildingCosts_Def steelFac      {};
        BuildingCosts_Def clothingFac   {};
        BuildingCosts_Def oilFac        {};
        BuildingCosts_Def weaponFac     {};
    };

    inline Costs costs {};

    enum class FactoryType {
        clothing = 1,
        wood,
        stone,
        steel,
        oil,
        weapon
    };

    struct Building {
        FactoryType facType {FactoryType::clothing}; // Type of factory

        SDL_Texture* facTex {}; // fac tex
        SDL_Rect facRect {}; // pos and width of fac tex

        // only stores the facs hitbox
        SDL_Rect hitbox {};

        int level {1}; // how many are stacked

        SDL_Texture* levelTex {};
        SDL_Rect levelRect {};

        // if the factory is on for example a forest
        bool onSpecField {};
    };

    struct Icons {
        SDL_Texture* clothingTex    {};
        SDL_Texture* woodTex        {};
        SDL_Texture* stoneTex       {};
        SDL_Texture* steelTex       {};
        SDL_Texture* oilTex         {};
        SDL_Texture* weaponTex      {};
    };

    inline Icons icons {};
    inline std::vector<Building> factorys {};

    // Resource Managment
    void removeResources(FactoryType type);

    // compares factory costs to player resources
    bool checkForResources(FactoryType type);

    void isOnSpecField(Building& building);

    // general funcs
    int init();
    void mouseClick();
    void spawnNewFac(glm::ivec2 mousePos, FactoryType type);
    void update();
}





namespace BUILDING::CITY {
    struct Building {

        SDL_Rect cityRect   {};
        SDL_Rect hitbox     {};

        int level {1};

        SDL_Texture* levelTex {};
        SDL_Rect levelRect    {};
    };

    // definition of the buildings cost
    inline BuildingCosts_Def cost {};

    // texture of the icon
    inline SDL_Texture* cityTex {};

    // vector
    inline std::vector<Building> citys {};

    // funcs
    int init();
    void update();
    void mouseClick();
    void spawnNew(glm::ivec2 mousePos, bool debug);
}





namespace BUILDING::MILITARYCAMP {
    struct Building {
        // icon and hitbox rect of building
        SDL_Rect iconRect       {};
        SDL_Rect hitbox         {};

        // level
        int level               {1};

        // level number
        SDL_Texture* levelTex   {};
        SDL_Rect levelRect      {};
    };

    // Building cost
    inline BuildingCosts_Def cost {};

    // texture of the icon
    inline SDL_Texture* campTex {};
    inline std::vector<Building> camps {};

    // funcs
    int init();
    void update();
    void mouseClick();
    void spawnNew();
    void levelUp(auto& curCamp);
}

#endif //STRATEGIE_GAME_BUILDINGS_HPP
