// 09.10.2026

#ifndef STRATEGIE_GAME_GENERALCLASSES_HPP
#define STRATEGIE_GAME_GENERALCLASSES_HPP

#include <chrono>
#include <fstream>

#include "../player/buildingsClasses.hpp"
#include "UIClasses.hpp"

namespace ch = std::chrono;

#include "glm/glm.hpp"
#include "glm/gtc/noise.hpp"

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>

// SDL2
namespace MAIN {
    // if in dev settings is selected a static
    // texture will be loaded
    inline bool useStaticMaps {};

    inline bool makeTerrainPNG {false};
    inline bool startInMainMenu {false};

    // for debug view
    // are only calculated if the f1 menu is opened
    namespace DEBUG {
        inline glm::ivec2 windowSize {};
        inline glm::ivec2 mousePositionRaw {};
        inline glm::ivec2 mousePositionWorld {};
        inline int seed {};
        inline float zoom {};
        inline int fps {};
        inline bool debugRendering {false};
    }

    namespace WINDOW {

        inline SDL_Renderer* rend {};
        inline SDL_Window* win {};

        inline glm::ivec2 scale {1920, 1080};
        inline std::string title {"Frontlines"};

        inline SDL_Surface* icon {};

        int init();
    }

    namespace CORE {

        // delta time in seconds
        inline float deltaTime {};

        // funcs
        void input(SDL_Event &e);
        void cleanup();

        namespace RENDERING {
            void manager(SDL_Event &e);
            void ship(const SDL_Rect &mapOffset, SDL_Renderer* rend);
            void buildings(const SDL_Rect &mapOffset, SDL_Renderer* rend);
        }

        // initialization funcs for
        // diffrent bs
        namespace INIT {
            void terrain();
            void subTerrain();
            void lod();

            int buildings();
            int ui();

            int readTerrainConfig();
            int readBuildingConfig();

            void makePlayerResources();

            inline uint32_t totalTime {};
        }
    }
}

// definition of the firste few colors
// TODO: add a config for colors and make it so that you can choose your color
#define Red         (SDL_Color){245, 0, 0, 100};
#define Red_Border  (SDL_Color){245, 200, 200, 100};
#define Clear       (SDL_Color){0, 0, 0, 0};

// territory asignment
namespace TERRITORY {
    struct territoryTile {
        SDL_Rect rect {};           // size and pos of the tile
        SDL_Color color = Clear;    // color of the field
        int ownerID {};             // the owner of this field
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
