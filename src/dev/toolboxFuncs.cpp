//
// Created by Tobias on 22.12.26.
//

//////////////////////////////////////////////
//////////////////////////////////////////////
//////////////////////////////////////////////

#include "../header/toolbox/collision.hpp"
#include "../header/toolbox/tomlHelpers.hpp"
#include "../header/toolbox/textureRelated.hpp"
#include "../header/toolbox/randomGen.hpp"
#include "../header/toolbox/mouse.hpp"
#include "../header/toolbox/uncatagorized.hpp"

#include "../header/misc/generalClasses.hpp"
#include "../header/dev/debugLogging.hpp"

//////////////////////////////////////////////
//////////////////////////////////////////////
//////////////////////////////////////////////



//
// COLLISION
//



namespace TOOLBOX::COLLISION {

    // returns true if theres a collision
    bool checkMouseCollision(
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

    // returns true upon collision
    bool checkHitboxCollision(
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

    // returns false if the tile isnt out of bouns (related to mapSize)
    bool tileOutOfBounds(const glm::ivec2 tilePos) {
        if (tilePos.x < 0 or
            tilePos.x > ADV_TERRAIN::mapSize.x - 1 or
            tilePos.y < 0 or
            tilePos.y > ADV_TERRAIN::mapSize.y - 1)
            return true;

        return false; // returns false if the tile isnt out of bouns (related to mapSize)
    }
}



//
// MOUSE
//



namespace TOOLBOX::MOUSE {

    glm::ivec2 findMouseTile() {
        // constants
        static const auto tileSize = static_cast<float>(ADV_TERRAIN::tileSize);
        static const float genericZoom = ADV_TERRAIN::genericZoom;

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

        return tilePos;
    }

    // finds the raw mouse position
    glm::ivec2 findMousePos() {
        const glm::ivec2 mousePos = findMouseTile();

        // check if tile is inside the world
        if (mousePos.x < 0) {
            LOG::ERR("pos err");
            return mousePos;
        }

        return mousePos;
    }

    // finds index of the tile directly under the mouse
    int findMouseIndex() {
        const glm::ivec2 mousePos = findMouseTile();

        // check if tile is inside the world
        if (mousePos.x < 0) {
            LOG::ERR("index err");
            return -1;
        }

        return mousePos.x + mousePos.y * ADV_TERRAIN::mapSize.x;
    }
}



//
// RANDOM
//



namespace TOOLBOX::RANDOM {

    float Float(const float min, const float max) {
        static std::random_device dev {};
        static std::mt19937 gen(dev());
        std::uniform_real_distribution<float> dis(min, max);

        return dis(gen);
    }

    int Int(const int min, const int max) {
        static std::random_device dev {};
        static std::mt19937 gen(dev());
        std::uniform_real_distribution<float> dis(static_cast<float>(min), static_cast<float>(max));

        // give out a random int (rounded and castet from float to int)
        return static_cast<int>(glm::round(dis(gen)));
    }

    int64_t Int64(const int64_t min, const int64_t max) {
        static std::random_device dev {};
        static std::mt19937 gen(dev());
        std::uniform_int_distribution<int64_t> dis(min, max);

        return dis(gen);
    }

    bool Bool(const float normalizedProbability) {
        static std::random_device dev {};
        static std::mt19937 gen(dev());
        std::uniform_real_distribution dis(0.0f, 1.0f);

        return dis(gen) < normalizedProbability;
    }
}



//
// TEXTURE RELATED
//



namespace TOOLBOX::TEX_RELATED {

    void lodMaker(
        const int downScaling,        // downscaling multiplier
        SDL_Texture*& refTex,    // original texture
        SDL_Texture*& goalTex   // the lod texture
        ) {

        SDL_Renderer* rend {MAIN::WINDOW::rend};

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

    int loadTexture(
    SDL_Texture*& tex,
    const std::string& path,
    const std::source_location loc
    ) {
        SDL_Surface* tempSurf = IMG_Load(path.c_str());
        tex = SDL_CreateTextureFromSurface(MAIN::WINDOW::rend, tempSurf);

        if (tex == nullptr) {
            std::string err = SDL_GetError();
            if (err.empty()) err = "couldnt get sdl error";
            LOG::INIT_ERR("Couldnt load " + path + " " + err, loc);
            SDL_FreeSurface(tempSurf);
            return -1;
        }

        SDL_FreeSurface(tempSurf);
        LOG::INIT_SUCCESS("Loaded " + path, loc);
        return 0;
    }

    int generateMinimap(
        SDL_Texture*&       refTex,
        const glm::ivec2    newScale,
        SDL_Texture*&       newTex
    ) {

        SDL_Renderer* rend {MAIN::WINDOW::rend};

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

    /*
     * converts strings to textures
     * text = string that is suppose to be converted (line breaks allowed)
     * fontColor = color of the font
     * dimensions = can be used to get the size of the created texture right away, (it does not set any size or smth, its for rendering later)
     * font = font
     * wrapLength = to be realy honest i still dont know what it does i only know it allows line breaks and i put it there for the love of the game ig
    */
    SDL_Texture* stringToTexture (
        const std::string& text,
        const SDL_Color& fontColor,
        glm::ivec2& dimensions,
        TTF_Font* font,
        const int wrapLength
    ) {

        SDL_Renderer* rend {MAIN::WINDOW::rend};

        SDL_Surface* textSurface = TTF_RenderUTF8_Blended_Wrapped(
            font,
            text.c_str(),
            fontColor,
            wrapLength
        );

        SDL_Texture* textTex =  SDL_CreateTextureFromSurface(rend, textSurface);

        dimensions = {textSurface->w, textSurface->h};

        SDL_FreeSurface(textSurface);

        return textTex;
    }

    double getTextureVramSize(
        SDL_Texture*& tex,
        const std::string& textureName,
        const bool logging
    ) {
        Uint32 format;
        int width, height;

        if (SDL_QueryTexture(tex, &format, nullptr, &width, &height) != 0) {
            LOG::ERR("Couldnt query tex: " + std::string(SDL_GetError()));
            return 0;
        }

        const int perPixel = SDL_BYTESPERPIXEL(format);
        const size_t vramSize = static_cast<size_t>(width) * height * perPixel;
        const double vramMB = static_cast<double>(vramSize) / (1024 * 1024);

        if (logging) LOG::INFO("Size of texture '" + textureName + "' in vram is " + std::to_string(vramMB) + "MB");
        return vramMB;
    }
}



//
// TOML HELPERS
//



namespace TOOLBOX::TOML::GENERAL {
    int openFile(
        const std::string_view& path,
        toml::table& file
    ) {

        try {
            file = toml::parse_file(path);
        }
        catch (std::exception& e) {
            LOG::ERR(e.what() + std::string(": ") + std::string(path));
            return -1;
        }

        return 0;
    }
}



namespace TOOLBOX::TOML::READ {

    int int32(
        const toml::table& table,
        const std::string_view key,
        int fallback,
        const bool debug
    ) {

        std::string debugString {};

        if (debug) {
            fallback = -1;
            debugString = "<<< DEBUG MODE >>> ";
        }

        const auto value = table.at_path(key).value_or(fallback);

        LOG::LOG_DUMPER(debugString + "Reading int " + std::string(key) + " with value " + std::to_string(value), LOG::LogType::INFO);

        if (debug and value == fallback) {
            LOG::WARN("Failed reading config " + std::string(key));
        }

        return value;
    }

    float float32(
        const toml::table& table,
        const std::string_view key,
        float fallback,
        const bool debug
    ) {

        std::string debugString {};

        if (debug) {
            fallback = -1;
            debugString = "<<< DEBUG MODE >>> ";
        }

        const auto value = table.at_path(key).value_or(fallback);

        LOG::LOG_DUMPER(debugString + "Reading float " + std::string(key) + " with value " + std::to_string(value), LOG::LogType::INFO);

        if (debug and value == fallback) {
            LOG::WARN("Failed reading config " + std::string(key));
        }

        return value;
    }

    glm::ivec2 ivec2(
        const toml::table& table,
        const std::string_view key,
        glm::ivec2 fallback,
        const bool debug
    ) {

        const auto* array = table.at_path(key).as_array();
        if (!array) return fallback;

        std::string debugString {};

        if (debug) {
            fallback = {-1, -1};
            debugString = "<<< DEBUG MODE >>> ";
        }

        const glm::ivec2 value {
            array->at(0).value_or(fallback.x),
            array->at(1).value_or(fallback.y)
        };

        LOG::LOG_DUMPER(debugString + "Reading int array " + std::string(key) + " with value " + std::to_string(value.x) + " x " + std::to_string(value.y), LOG::LogType::INFO);

        if (debug and value == fallback) {
            LOG::WARN("Failed reading config " + std::string(key));
        }

        return value;
    }

    glm::vec2 vec2(
        const toml::table& table,
        const std::string_view key,
        glm::vec2 fallback,
        const bool debug
    ) {
        const auto* array = table.at_path(key).as_array();
        if (!array) return fallback;

        std::string debugString {};

        if (debug) {
            fallback = {-1, -1};
            debugString = "<<< DEBUG MODE >>> ";
        }

        const glm::vec2 value {
            array->at(0).value_or(fallback.x),
            array->at(1).value_or(fallback.y)
        };

        LOG::LOG_DUMPER(debugString + "Reading float array " + std::string(key) + " with value " + std::to_string(value.x) + " x " + std::to_string(value.y), LOG::LogType::INFO);

        if (debug and value == fallback) {
            LOG::WARN("Failed reading config " + std::string(key));
        }

        return value;
    }

    std::string string(
        const toml::table& table,
        const std::string_view key,
        std::string fallback,
        const bool debug
    ) {

        std::string debugString {};

        if (debug) {
            fallback = "XXX-XXX";
            debugString = "<<< DEBUG MODE >>> ";
        }

        const std::string value {table.at_path(key).value_or(fallback)};

        LOG::LOG_DUMPER(debugString + "Reading string " + std::string(key) + " with value " + value, LOG::LogType::INFO);

        if (debug and value == fallback) {
            LOG::WARN("Failed reading config " + std::string(key));
        }

        return value;
    }
}



//
// UNCATAGORIZED
//



namespace TOOLBOX::DEFAULT {

    void updatePlayerRes(const PLAYER::Resources_Def& updated) {

        auto& playerRes {PLAYER::resources};

        playerRes.wood      += updated.wood;
        playerRes.stone     += updated.stone;
        playerRes.steel     += updated.steel;
        playerRes.clothes   += updated.clothes;
        playerRes.oil       += updated.oil;
        playerRes.weapons   += updated.weapons;
        playerRes.money     += updated.money;
    }

    void drawBuildingLevelCounter(
        const int level,                    // level of building
        const SDL_Rect& hitbox,             // hitbox of building
        SDL_Rect& levelCounterRect,         // drect of the level textbox
        SDL_Texture*& levelCounterTexture   // tex of the level text
    ) {

        // transform int level -> sdl Texture
        std::string text {std::to_string(level)};

        SDL_Surface *textSurface {
            TTF_RenderUTF8_Solid(
                UI::FONTS::robotoMonoBold,
                text.c_str(),
            {30, 30, 30, 255}
            )};

        SDL_Texture *numberTex {SDL_CreateTextureFromSurface(MAIN::WINDOW::rend, textSurface)};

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

    void updateBuildingLevelCounter(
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
                UI::FONTS::robotoMonoBold,
            text.c_str(),
            {30, 30, 30, 255}
            )};

        temp = SDL_CreateTextureFromSurface(MAIN::WINDOW::rend, textSurface);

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

    SDL_Rect screenSpaceMapping(
        const SDL_Rect& object,
        const SDL_Rect& mapOffset
    ) {

        // local scale
        const float scale {ADV_TERRAIN::genericZoom * PLAYER::zoom};

        return {
            static_cast<int>(object.x * scale + mapOffset.x),
            static_cast<int>(object.y * scale + mapOffset.y),
            static_cast<int>(object.w * scale),
            static_cast<int>(object.h * scale)
        };
    }

    void drawBorder(
        const SDL_Rect& rect,
        const int borderWidth
    ) {
        SDL_Renderer* rend {MAIN::WINDOW::rend};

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
