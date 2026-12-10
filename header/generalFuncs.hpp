//
// Created by tobias on 22.10.26.
//

#ifndef STRATEGIE_GAME_GENERALFUNCS_HPP
#define STRATEGIE_GAME_GENERALFUNCS_HPP

// SYSTEM
#include <chrono>
#include <format>
#include <random>

// HEADER
#include "buildingsClasses.hpp"
#include "terrain/terrainClasses.hpp"
#include "terrain/advTerrain.hpp"
#include "generalClasses.hpp"
#include "debugLogging.hpp"
#include "UIClasses.hpp"

// GLM
#include "glm/glm.hpp"
#include "glm/gtc/noise.hpp"

// SDL
#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>

// Funcs used all over the game
namespace TOOLBOX {

    //
    //      This namespace is for funcs that are used all across the game
    //

    // |===========================================|
    // |    Helper func for mouse related stuff    |
    // |===========================================|

    inline glm::ivec2 findMouseTile() {
        // constants
        static constexpr float tileSize = ADV_TERRAIN::tileSize;
        static constexpr float genericZoom = ADV_TERRAIN::genericZoom;

        glm::ivec2 mousePos {};
        SDL_GetMouseState(&mousePos.x, &mousePos.y);

        const float zoom = PLAYER::zoom;

        // calcs the mouse pos minus the world map offset
        const glm::vec2 mouseWorldPos {
            mousePos.x - PLAYER::camOffset.x * zoom,
            mousePos.y - PLAYER::camOffset.y * zoom
        };

        // calcs the tile size of the current players zoom
        // and the generic worlds scale (32 * 0.1f * 1f, for example)
        const float playerTileSize = tileSize * genericZoom * zoom;

        // calcs the tile cords that are under the mouse with std::floor
        // (std::floor basicly rounds to the next biggest/smallest number)
        const glm::ivec2 tilePos {
            std::floor(mouseWorldPos.x / playerTileSize),
            std::floor(mouseWorldPos.y / playerTileSize)
        };

        // checkup
        if (tilePos.x < 0 or
            tilePos.x >= ADV_TERRAIN::mapSize.x or
            tilePos.y < 0 or
            tilePos.y >= ADV_TERRAIN::mapSize.y) {

            return {0, 0};
        }

//        LOG::DEBUG("mouse click pos: " + std::to_string(tilePos.x) + ", " + std::to_string(tilePos.y));

        return tilePos;
    }

    // |============================================|
    // |    Find Mouse Position Relativ to Tiles    |
    // |============================================|

    inline glm::ivec2 findMousePos() {
        glm::ivec2 mousePos = findMouseTile();

        // check if tile is inside the world
        if (mousePos.x < 0) {
            LOG::ERR("pos err");
            return mousePos;
        }

        return mousePos;
    }

    // |==================================================|
    // |    Find the Index of the Tile under the Mouse    |
    // |==================================================|

    inline int findMouseIndex() {
        glm::ivec2 mousePos = findMouseTile();

        // check if tile is inside the world
        if (mousePos.x < 0) {
            LOG::ERR("index err");
            return -1;
        }

        return mousePos.x + mousePos.y * ADV_TERRAIN::mapSize.x;
    }

    // |===================================|
    // |    Add/Remove Player Resources    |
    // |===================================|

    // +/- player resources
    inline void updatePlayerRes(
        const int wood = 0,
        const int stone = 0,
        const int steel = 0,
        const int clothes = 0,
        const int oil = 0,
        const int weapons = 0
        ) {

        auto& playerRes {PLAYER::resources};

        playerRes.wood      += wood;
        playerRes.stone     += stone;
        playerRes.steel     += steel;
        playerRes.clothes   += clothes;
        playerRes.oil       += oil;
        playerRes.weapons   += weapons;
    }

    // |============================================|
    // |    Check Mouse Collision X Box Collider    |
    // |============================================|

    inline bool checkMouseCollision(
        const glm::ivec2 mouse, // mouse position
        const SDL_Rect &hitbox  // hitbox of a object
        ) {
        if (mouse.x >= hitbox.x &&
            mouse.x < hitbox.x + hitbox.w &&
            mouse.y >= hitbox.y &&
            mouse.y < hitbox.y + hitbox.h) {
            return true;
        }

        return false;
    }

    // |=========================================|
    // |    Check Box Collider X Box Collider    |
    // |=========================================|

    inline bool checkHitboxCollision(
        const SDL_Rect &boxA,    // AABB hitbox 1
        const SDL_Rect &boxB     // AABB hitbox 2
        ) {
        if (boxA.x + boxA.w > boxB.x &&
            boxA.x < boxB.x + boxB.w &&
            boxA.y + boxA.h > boxB.y &&
            boxA.y < boxB.y + boxB.h) {
            return true;
        }

        return false;
    }

    // |=================================|
    // |    Check out of Bounds (Tile)   |
    // |=================================|

    inline bool tileOutOfBounds(const glm::ivec2 tilePos) {
        if (tilePos.x < 0 or
            tilePos.x > ADV_TERRAIN::mapSize.x - 1 or
            tilePos.y < 0 or
            tilePos.y > ADV_TERRAIN::mapSize.y - 1)
            return true;

        return false; // returns false if the tile isnt out of bouns (related to mapSize)
    }

    // |====================================================|
    // |    Setup for Buildings Level in the Bottom Left    |
    // |====================================================|

    inline void drawBuildingLevelCounter(
        const int level,                    // level of building
        const SDL_Rect& hitbox,             // hitbox of building
        SDL_Rect& levelCounterRect,         // drect of the level textbox
        SDL_Texture*& levelCounterTexture   // tex of the level text
        ) {

        // transform int level -> sdl Texture
        std::string text {std::to_string(level)};

        SDL_Surface *textSurface {
            TTF_RenderUTF8_Solid(
                UI::fonts.RobotoMonoBold,
                text.c_str(),
            {30, 30, 30, 255}
            )};

        SDL_Texture *numberTex {SDL_CreateTextureFromSurface(SDL::WINDOW::rend, textSurface)};

        // check if everything went right
        if (textSurface == nullptr or numberTex == nullptr) {
            LOG::WARN("Couldnt create level Texture in toolbox func");

            SDL_FreeSurface(textSurface);
            SDL_DestroyTexture(numberTex);

            return;
        }

        // get double of the width and height of the text
        int textWidth   {textSurface->w * 2};
        int textHeight  {textSurface->h * 2};

        SDL_Rect drect {
            hitbox.x + 10,
            hitbox.y + hitbox.h - textHeight,
            textWidth,
            textHeight
        };

        // update tex & rect
        levelCounterTexture = numberTex;
        levelCounterRect = drect;

        // free memory
        SDL_FreeSurface(textSurface);
    }

    // |===========================================|
    // |    Updates the Buildings Level Counter    |
    // |===========================================|

    inline void updateBuildingLevelCounter(
        const int level,                    // level of the building
        const SDL_Rect& hitbox,             // hitbox of building
        SDL_Rect& levelCounterRect,         // drect of the level textbox
        SDL_Texture*& levelCounterTexture   // tex of the level text
        ) {
        SDL_Texture *temp   {};

        // make new tex
        std::string text {std::to_string(level)};
        SDL_Surface *textSurface {
            TTF_RenderUTF8_Solid(
                UI::fonts.RobotoMonoBold,
            text.c_str(),
            {30, 30, 30, 255}
            )};

        temp = SDL_CreateTextureFromSurface(SDL::WINDOW::rend, textSurface);

        if (temp == nullptr or textSurface == nullptr) {
            LOG::ERR("Couldnt create level Texture");

            SDL_FreeSurface(textSurface);
            SDL_DestroyTexture(temp);

            return;
        }

        int textWidth  {textSurface->w * 2};
        int textHeight {textSurface->h * 2};

        SDL_Rect drect {
            hitbox.x + 10,
            hitbox.y + hitbox.h - textHeight,
            textWidth,
            textHeight
        };

        levelCounterRect = drect;
        levelCounterTexture = temp;

        // Free Memory
        SDL_FreeSurface(textSurface);
    }

    // |====================================================================|
    // |    Translates the raw building position into screen space cords    |
    // |====================================================================|

    inline SDL_Rect screenSpaceMapping(const SDL_Rect& object, const SDL_Rect& mapOffset) {

        // local scale
        const float scale {ADV_TERRAIN::genericZoom * PLAYER::zoom};

        return {
            static_cast<int>(object.x * scale + mapOffset.x),
            static_cast<int>(object.y * scale + mapOffset.y),
            static_cast<int>(object.w * scale),
            static_cast<int>(object.h * scale)
        };
    }

    // |=====================|
    // |    LoD Generator    |
    // |=====================|

    inline void lodMaker(
        const int downScaling,        // downscaling multiplier
        SDL_Texture*& refTex,    // original texture
        SDL_Texture*& goalTex   // the lod texture
        ) {

        SDL_Renderer* rend {SDL::WINDOW::rend};

        int originalWidth {}, originalHeight {};
        SDL_QueryTexture(refTex, nullptr, nullptr, &originalWidth, &originalHeight);

        glm::ivec2 lodSize {
            originalWidth / downScaling,
            originalHeight / downScaling
        };

        if (goalTex == nullptr) {

            LOG::INFO("generating new LoD");

            goalTex = SDL_CreateTexture(
                rend,
                SDL_PIXELFORMAT_RGBA8888,
                SDL_TEXTUREACCESS_TARGET,
                lodSize.x,
                lodSize.y
            );
        }

        if (goalTex == nullptr) {
            std::string err = SDL_GetError();
            LOG::ERR("Couldnt create LoD Tex " + err);
            return;
        }

        LOG::INIT_SUCCESS("LoD Created");

        SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "linear");

        SDL_SetRenderTarget(rend, goalTex);
        SDL_SetRenderDrawColor(rend, 0,0,0,0);
        SDL_RenderClear(rend);

        SDL_RenderCopy(rend, refTex, nullptr, nullptr);

        SDL_SetRenderTarget(rend, nullptr);

        int width {}, height {};
        SDL_QueryTexture(goalTex, nullptr, nullptr, &width, &height);

        LOG::INIT_SUCCESS("LoD: w " + std::to_string(width) + " h " + std::to_string(height));
    }

    // |===========================================|
    // |    Checks for collision for mouse X UI    |
    // |===========================================|

    // hitboxes of all ui elements
    inline std::vector<SDL_Rect> UIHitbox {};
    inline bool checkMouseUICollision(const glm::ivec2 mousePos) {
        for (const auto hitbox : UIHitbox) {
            if (checkMouseCollision(mousePos, hitbox)) return true;
        }
        return {};
    }

    // |=================================================|
    // |    Loades Texture from file into SDL_Texture    |
    // |=================================================|

    inline int loadTexture(SDL_Texture*& tex, const std::string& path) {
        SDL_Surface* tempSurf = IMG_Load(path.c_str());
        tex = SDL_CreateTextureFromSurface(SDL::WINDOW::rend, tempSurf);

        if (tex == nullptr) {
            std::string err = SDL_GetError();
            if (err.empty()) err = "couldnt get sdl error";
            LOG::INIT_ERR("Couldnt load " + path + " " + err);
            SDL_FreeSurface(tempSurf);
            return -1;
        }

        SDL_FreeSurface(tempSurf);
        LOG::INIT_SUCCESS("Loaded " + path);
        return 0;
    }

    // |==================================|
    // |    Random variable generators    |
    // |==================================|

    namespace RANDOM {

        // |==============================|
        // |    Random float Generator    |
        // |==============================|

        inline float Float(const float min, const float max) {
            static std::random_device dev {};
            static std::mt19937 gen(dev());
            std::uniform_real_distribution<float> dis(min, max);
            return dis(gen);
        }

        // |============================|
        // |    Random int Generator    |
        // |============================|

        inline int Int(const int min, const int max) {
            static std::random_device dev {};
            static std::mt19937 gen(dev());
            std::uniform_real_distribution<float> dis(static_cast<float>(min), static_cast<float>(max));

            // give out a random int (rounded and castet from float to int)
            return static_cast<int>(glm::round(dis(gen)));
        }

        // | ===========================|
        // |    Random long Generator   |
        // |============================|

        inline int64_t Int64(const int64_t min, const int64_t max) {
            static std::random_device dev {};
            static std::mt19937 gen(dev());
            std::uniform_int_distribution<int64_t> dis(min, max);

            return dis(gen);
        }

        // |================================|
        // |    Random boolean Generator    |
        // |================================|

        inline bool Bool(const float normalizedProbability) {
            static std::random_device dev {};
            static std::mt19937 gen(dev());
            std::uniform_real_distribution dis(0.0f, 1.0f);

            return dis(gen) < normalizedProbability;
        }

    }

    // |========================|
    // |    Generate Minimap    |
    // |========================|

    inline int generateMinimap(
        SDL_Texture*&       refTex,
        const glm::ivec2    newScale,
        SDL_Texture*&       newTex
        ) {

        SDL_Renderer* rend {SDL::WINDOW::rend};

        // create tex
        newTex = SDL_CreateTexture(
            rend,
            SDL_PIXELFORMAT_RGBA8888,
            SDL_TEXTUREACCESS_TARGET,
            newScale.x,
            newScale.y);

        if (newTex == nullptr) {
            std::string err = SDL_GetError();
            if (err.empty()) err = "couldnt get sdl error";
            LOG::INIT_ERR("Couldnt create minimap tex " + err);
            return -1;
        }

        // rend
        SDL_SetRenderTarget(rend, newTex);
        SDL_RenderCopy(rend, refTex, nullptr, nullptr);
        SDL_SetRenderTarget(rend, nullptr);

        return 0;
    }

    // |==============================|
    // |    Draw Border of an Rect    |
    // |==============================|

    inline void drawBorder(const SDL_Rect& rect, const int borderWidth) {
        SDL_Renderer* rend {SDL::WINDOW::rend};

        for (int i {0}; i < borderWidth; i++) {
            SDL_Rect borderRect {
                rect.x + i,
                rect.y + i,
                rect.w - i * 2,
                rect.h - i * 2
            };

            SDL_RenderDrawRect(rend, &borderRect);
        }
    }
}

#endif //STRATEGIE_GAME_GENERALFUNCS_HPP
