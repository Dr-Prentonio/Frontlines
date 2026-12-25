#include "../header/misc/generalClasses.hpp"

#include "../header/map/advTerrain.hpp"
#include "../header/map/terrainClasses.hpp"

#include <random>

#include "../header/misc/UIClasses.hpp"
#include "../header/dev/debugLogging.hpp"
#include "../header/toolbox/textureRelated.hpp"
#include "../header/toolbox/tomlHelpers.hpp"

int MAIN::WINDOW::init() {

    toml::table file {};

    try {
        file = toml::parse_file("./config/general.toml");
    }
    catch (std::exception& e) {
        LOG::INIT_ERR("Couldnt open general config file: " + std::string(e.what()));
        return -1;
    }

    title = TOOLBOX::TOML::READ::string(file, "window.title", "Frontlines", true);
    scale = TOOLBOX::TOML::READ::ivec2(file, "window.scale", {1920, 1080}, true);

    // MAIN INIT
    LOG::INIT_SUCCESS("Begin MAIN init");
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_EVENTS | SDL_INIT_AUDIO) < 0) {
        LOG::INIT_ERR("MAIN init error");
        return -1;
    }
    LOG::INIT_SUCCESS("MAIN init success");

    // Init Window
    win = SDL_CreateWindow(
        title.c_str(),
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        scale.x,
        scale.y,
        SDL_WINDOW_SHOWN
        );
    if (win == nullptr) {
        LOG::INIT_ERR("MAIN window couldnt be created");
        return -1;
    }

    icon = IMG_Load("assets/knigaCar.jpg");

    if (icon == nullptr) {
        std::string err = SDL_GetError();
        LOG::WARN("Window icon couldnt be loaded: " + err);
    } else {
        SDL_SetWindowIcon(win, icon);
    }

    // Renderer Init
    rend = SDL_CreateRenderer(
        win,
        -1,
        SDL_RENDERER_ACCELERATED
        );
    if (rend == nullptr) {
        LOG::INIT_ERR("MAIN renderer couldnt be created");
        return -1;
    }
    SDL_SetRenderDrawBlendMode(rend, SDL_BLENDMODE_BLEND);

    LOG::INIT_SUCCESS("MAIN Init success, window and renderer initialized");

    // TTF Init
    if (TTF_Init() < 0) {
        LOG::INIT_ERR("TTF couldnt be initialized");
        return -1;
    }

    namespace FONT = UI::FONTS;

    FONT::terminessNormal   = TTF_OpenFont("assets/Font/TerminessNerdFont-Regular.ttf", 24);
    FONT::terminessBold     = TTF_OpenFont("assets/Font/TerminessNerdFont-Bold.ttf",    24);
    FONT::robotoMonoBold    = TTF_OpenFont("assets/Font/RobotoMono-Bold.ttf",           22);

    if (FONT::terminessBold     == nullptr      ||
        FONT::terminessNormal   == nullptr    ||
        FONT::robotoMonoBold    == nullptr    ) {

        LOG::INIT_ERR(TTF_GetError());
    }

    LOG::INIT_SUCCESS("Initialized TTF success");

    return 0;
}

// map init (eg grass)
void MAIN::MAIN::INIT::terrain() {
    const uint32_t timeOld = SDL_GetTicks();

    ADV_TERRAIN::BASE::createBaseLayer();
    ADV_TERRAIN::DESERT::createDeserts();
    ADV_TERRAIN::WATER::LAKE::createLake();
    ADV_TERRAIN::WATER::OCEAN::createOceans();
    ADV_TERRAIN::MOUNTAIN::createMountains();

    const uint32_t time = SDL_GetTicks() - timeOld;
    totalTime += time;
    LOG::INFO(RED "Milliseconds for map init: " + std::to_string(time) + RESET);
}

// sub map init (eg forests)
void MAIN::MAIN::INIT::subTerrain() {
    const uint32_t timeOld = SDL_GetTicks();

    TERRAIN::FOLIAGE::GENERAL::init(); // load textures

    TERRAIN::FOLIAGE::FOREST::generate();
    TERRAIN::FOLIAGE::COTTON::generate();
    TERRAIN::FOLIAGE::OIL::generate();
    TERRAIN::FOLIAGE::STONE::generate();

    TERRAIN::FOLIAGE::GENERAL::drawIcons();

    TERRAIN::FOLIAGE::GENERAL::fuseMap();

    const uint32_t time = SDL_GetTicks() - timeOld;
    totalTime += time;
    LOG::INFO(RED "Milliseconds for sub map init: " + std::to_string(time) + RESET);
}

// makes the map lods
void MAIN::MAIN::INIT::lod() {
    const uint32_t timeOld = SDL_GetTicks();

    namespace LOD = TERRAIN::LOD;
    using namespace TOOLBOX::TEX_RELATED;

    // raw map size
    getTextureVramSize(ADV_TERRAIN::mapTexture, "raw map texture");

    // generate lods
    lodMaker(2, ADV_TERRAIN::mapTexture, LOD::LoD1);
    getTextureVramSize(LOD::LoD1, "LoD1 - highest resolution");

    lodMaker(4, ADV_TERRAIN::mapTexture, LOD::LoD2);
    getTextureVramSize(LOD::LoD2, "LoD2 - middle resolution");

    lodMaker(8, ADV_TERRAIN::mapTexture, LOD::LoD3);
    getTextureVramSize(LOD::LoD3, "LoD3 - lowes resolution");

    const uint32_t time = SDL_GetTicks() - timeOld;
    totalTime += time;
    LOG::INFO(RED "Milliseconds for LoD making: " + std::to_string(time) + RESET);
}

// init for building icons
int MAIN::MAIN::INIT::buildings() {
    const uint32_t timeOld = SDL_GetTicks();

    // factory icons
    if (BUILDING::FACTORY::init() != 0) {
        LOG::INIT_ERR("Couldnt initialize factorys");
        return -1;
    }

    // city related icons
    if (BUILDING::CITY::init() != 0) {
        LOG::INIT_ERR("Couldnt initialize citys");
        return -1;
    }

    // military camp related icons
    if (BUILDING::MILITARYCAMP::init() != 0) {
        LOG::INIT_ERR("Couldnt initialize military camps");
        return -1;
    }

    // seaport
    if (BUILDING::DOCKS::init() != 0) {
        LOG::INIT_ERR("Couldnt initialize docks");
        return -1;
    }

    // loging
    LOG::INIT_SUCCESS("Initialized Buildings successfully");

    const uint32_t time = SDL_GetTicks() - timeOld;
    totalTime += time;
    LOG::INFO(RED "Milliseconds for buildings init: " + std::to_string(time) + RESET);

    return 0;
}

int MAIN::MAIN::INIT::ui() {
    const uint32_t timeOld = SDL_GetTicks();

    // tool selection bar
    if (UI::TOOL::SELECT::init() != 0) {
        LOG::INIT_ERR("Couldnt init tool select");
        return -1;
    }

    // building tool bar
    if (UI::TOOL::BUILDTOOL::init() != 0) {
        LOG::INIT_ERR("Couldnt init build tool");
        return -1;
    }

    LOG::INIT_SUCCESS("Initialized UI successfully");

    TOOLBOX::TEX_RELATED::lodMaker(100, ADV_TERRAIN::mapTexture, UI::MINIMAP::minimap);
    SDL_QueryTexture(UI::MINIMAP::minimap, nullptr, nullptr, &UI::MINIMAP::texSize.x, &UI::MINIMAP::texSize.y);

    LOG::INFO("Loaded minimap");

    const uint32_t time = SDL_GetTicks() - timeOld;
    totalTime += time;
    LOG::INFO(RED "Milliseconds for UI init: " + std::to_string(time) + RESET);

    return 0;
}

// initalizes the resources that the player needs to play the game
void MAIN::MAIN::INIT::makePlayerResources() {
    auto& res = PLAYER::resources;

    if (res.money <= 0) {
        res.money = 500;
        res.steel = 150;
        res.stone = 200;
        res.wood  = 200;
    }
}
