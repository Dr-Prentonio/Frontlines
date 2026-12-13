//
// Created by tobias on 16.10.26.
//

#ifndef STRATEGIE_GAME_BUILDINGS_HPP
#define STRATEGIE_GAME_BUILDINGS_HPP

#include <vector>
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>

#include "PlayerHeader.hpp"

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

    namespace FACTORY {

        // individual cost for the factorys
        struct Costs {

            const BuildingCosts_Def woodFac {
                .wood  = 50,
                .stone = 25,
                .steel = 25,
                .money = 150
            };

            const BuildingCosts_Def stoneFac {
                .wood  = 70,
                .stone = 30,
                .steel = 30,
                .money = 175
            };

            const BuildingCosts_Def steelFac {
                .wood  = 60,
                .stone = 60,
                .steel = 60,
                .money = 200
            };

            const BuildingCosts_Def clothingFac {
                .wood  = 50,
                .stone = 50,
                .steel = 60,
                .money = 200
            };

            const BuildingCosts_Def oilFac {
                .wood  = 75,
                .stone = 150,
                .steel = 250,
                .money = 800
            };

            const BuildingCosts_Def weaponFac {
                .wood = 75,
                .stone = 150,
                .steel = 225,
                .money = 650
            };
        };

        constexpr Costs costs {};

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

    namespace CITY {
        struct Building {

            SDL_Rect cityRect   {};
            SDL_Rect hitbox     {};

            int level {1};

            SDL_Texture* levelTex {};
            SDL_Rect levelRect    {};
        };

        // definition of the buildings cost
        constexpr BuildingCosts_Def cost {
            .wood  = 75,
            .stone = 75,
            .steel = 150,
            .money = 500
        };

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

    namespace MILITARYCAMP {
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
        constexpr BuildingCosts_Def cost {
            .wood  = 150,
            .stone = 150,
            .steel = 175,
            .money = 500
        };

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
}


#endif //STRATEGIE_GAME_BUILDINGS_HPP
