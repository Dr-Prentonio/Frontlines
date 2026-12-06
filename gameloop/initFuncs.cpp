#include "../header/generalClasses.hpp"
#include "../header/generalFuncs.hpp"

#include "../header/terrain/advTerrain.hpp"
#include "../header/terrain/terrainClasses.hpp"

#include <cstdlib>
#include <random>

#include "../header/UIClasses.hpp"
#include "../header/debugLogging.hpp"

int SDL::WINDOW::init() {

    // SDL INIT
    LOG::INIT_SUCCESS("Begin SDL init");
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_EVENTS | SDL_INIT_AUDIO) < 0) {
        LOG::INIT_ERR("SDL init error");
        return -1;
    }
    LOG::INIT_SUCCESS("SDL init success");

    // Init Window
    win = SDL_CreateWindow(
        title,
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        scale.x,
        scale.y,
        SDL_WINDOW_SHOWN
        );
    if (win == nullptr) {
        LOG::INIT_ERR("SDL window couldnt be created");
        return -1;
    }

    icon = IMG_Load("knigaCar.jpg");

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
        LOG::INIT_ERR("SDL renderer couldnt be created");
        return -1;
    }
    SDL_SetRenderDrawBlendMode(rend, SDL_BLENDMODE_BLEND);

    LOG::INIT_SUCCESS("SDL Init success, window and renderer initialized");

    // TTF Init
    if (TTF_Init() < 0) {
        LOG::INIT_ERR("TTF couldnt be initialized");
        return -1;
    }

    UI::fonts.terminessItalic   = TTF_OpenFont("assets/Font/TerminessNerdFont-Italic.ttf",  20);
    UI::fonts.terminessNormal   = TTF_OpenFont("assets/Font/TerminessNerdFont-Regular.ttf", 24);
    UI::fonts.terminessBold     = TTF_OpenFont("assets/Font/TerminessNerdFont-Bold.ttf",    24);
    UI::fonts.RobotoMonoBold    = TTF_OpenFont("assets/Font/RobotoMono-Bold.ttf",           22);

    if (UI::fonts.terminessItalic   == nullptr    ||
        UI::fonts.terminessBold     == nullptr      ||
        UI::fonts.terminessNormal   == nullptr    ||
        UI::fonts.terminessNormal   == nullptr    ) {

        LOG::INIT_ERR(TTF_GetError());
    }

    LOG::INIT_SUCCESS("Initialized TTF success");

    return 0;
}

// terrain init (eg grass)
void SDL::MAIN::INIT::terrain() {
    const uint32_t timeOld = SDL_GetTicks();

    ADV_TERRAIN::BASE::createBaseLayer();
    ADV_TERRAIN::DESERT::createDeserts();
    ADV_TERRAIN::WATER::LAKE::createLake();
    ADV_TERRAIN::WATER::OCEAN::createOceans();
    ADV_TERRAIN::MOUNTAIN::createMountains();

    const uint32_t time = SDL_GetTicks() - timeOld;
    totalTime += time;
    LOG::INFO(RED "Milliseconds for terrain init: " + std::to_string(time));
}

// sub terrain init (eg forests)
void SDL::MAIN::INIT::subTerrain() {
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
    LOG::INFO(RED "Milliseconds for sub terrain init: " + std::to_string(time));
}

// makes the map lods
void SDL::MAIN::INIT::lod() {
    const uint32_t timeOld = SDL_GetTicks();

    // generate lods
    TOOLBOX::lodMaker(2, ADV_TERRAIN::mapTexture, TERRAIN::LOD::LoD1);
    TOOLBOX::lodMaker(4, ADV_TERRAIN::mapTexture, TERRAIN::LOD::LoD2);
    TOOLBOX::lodMaker(8, ADV_TERRAIN::mapTexture, TERRAIN::LOD::LoD3);

    // TODO: fix minimap generation, or implement other map system
    // generate minimap
    /*        if (TOOLBOX::generateMinimap(
                ADV_TERRAIN::mapTexture,
                {128, 128},
                ADV_TERRAIN::minimapTexture
                ) != 0) {

                LOG::ERR("err in gen minimap");
                return -1;
            }
    */

    const uint32_t time = SDL_GetTicks() - timeOld;
    totalTime += time;
    LOG::INFO(RED "Milliseconds for LoD making: " + std::to_string(time));
}

// init for building icons
int SDL::MAIN::INIT::buildings() {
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

    // loging
    LOG::INIT_SUCCESS("Initialized Buildings successfully");

    const uint32_t time = SDL_GetTicks() - timeOld;
    totalTime += time;
    LOG::INFO(RED "Milliseconds for buildings init: " + std::to_string(time));

    return 0;
}

int SDL::MAIN::INIT::ui() {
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

    const uint32_t time = SDL_GetTicks() - timeOld;
    totalTime += time;
    LOG::INFO(RED "Milliseconds for UI init: " + std::to_string(time));

    return 0;
}
