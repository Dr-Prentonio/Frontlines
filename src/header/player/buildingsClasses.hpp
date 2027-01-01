//
// Created by tobias on 16.10.26.
//

#ifndef STRATEGIE_GAME_BUILDINGS_HPP
#define STRATEGIE_GAME_BUILDINGS_HPP

#include <vector>
#include <SDL2/SDL.h>

#include "playerHeader.hpp"

#include "glm/glm.hpp"


// TODO: restructure the entier namespace into multiple headers (eg. buildingCost.hpp and buildingFuncs.hpp)


namespace BUILDING {

    // which building is selected in the build menu
    inline int uiBuildingIndex {};

    struct BuildingCosts_Def {
        int wood, stone, steel, money;
    };

    struct Building {
        SDL_Rect rect   {};
        SDL_Rect hitbox     {};

        int level {1};

        SDL_Texture* levelTex {};
        SDL_Rect levelRect    {};
    };

    // Transforms building costs into player resources
    PLAYER::Resources_Def costsTransform(BuildingCosts_Def cost);

    // compares the cost to the player res
    // true if enough resources
    bool comparePlayerRes(BuildingCosts_Def cost);

    // if a building has collision with the Mouse
    // true = collision, false = no collision
    // mouseGridPos = mouse position in the raw world cors (standard 1024 x 512) multiplied with tile size
    // buildings = vector of all of the buildings type
    bool inMouseCollision(glm::ivec2 mouseGridPos, const std::vector<Building>& buildings);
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

        // TODO: remove a local facTex and instead use facType in renderer to save vram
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

    // checks for collision with mouse cords and a factory
    // true = collision, false = no collision
    // mouseGridPos = mouse position in the raw world cors (standard 1024 x 512) multiplied with tile size
    bool facMouseCollision(glm::ivec2 mouseGridPos);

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





namespace BUILDING::DOCKS {
    inline BuildingCosts_Def cost {};

    inline SDL_Texture* docksTex {};
    inline std::vector<Building> docks {};

    int init();
    bool waterTilesNearby(int index);
    void mouseClick();
    void spawnNew(glm::ivec2 gridMousePos);
}

#endif //STRATEGIE_GAME_BUILDINGS_HPP
