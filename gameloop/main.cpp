#include <thread>

// sdl2
#include <SDL2/SDL.h>

// own classes
#include "../header/generalClasses.hpp"
#include "../header/buildingsClasses.hpp"
#include "../header/devModeClasses.hpp"
#include "../header/debugLogging.hpp"
#include "../header/terrain/terrainClasses.hpp"

//
// GRR FOR loops Very VERRY bad grr
//

// cleanup func
void cleanup() {
    LOG::INFO("Cleaning Up");

    SDL_DestroyTexture(TERRITORY::layerTexture);

    // free map textures
    SDL_DestroyTexture(TERRAIN::LOD::LoD1);
    SDL_DestroyTexture(TERRAIN::LOD::LoD2);
    SDL_DestroyTexture(TERRAIN::LOD::LoD3);

    // free building icons
    SDL_DestroyTexture(BUILDING::FACTORY::icons.clothingTex);
    SDL_DestroyTexture(BUILDING::FACTORY::icons.oilTex);
    SDL_DestroyTexture(BUILDING::FACTORY::icons.steelTex);
    SDL_DestroyTexture(BUILDING::FACTORY::icons.stoneTex);
    SDL_DestroyTexture(BUILDING::FACTORY::icons.woodTex);
    SDL_DestroyTexture(BUILDING::CITY::cityTex);
    SDL_DestroyTexture(BUILDING::MILITARYCAMP::campTex);

    // free terrain icons
    SDL_DestroyTexture(TERRAIN::FOLIAGE::GENERAL::textures.cotton);
    SDL_DestroyTexture(TERRAIN::FOLIAGE::GENERAL::textures.spruce);
    SDL_DestroyTexture(TERRAIN::FOLIAGE::GENERAL::textures.oak);

    // free ui icons
    SDL_DestroyTexture(UI::TOOL::SELECT::textures.build);
    SDL_DestroyTexture(UI::TOOL::SELECT::textures.war);
    SDL_DestroyTexture(UI::TOOL::BUILDTOOL::textures.city);
    SDL_DestroyTexture(UI::TOOL::BUILDTOOL::textures.factory);

    SDL_DestroyRenderer(SDL::WINDOW::rend);
    SDL_DestroyWindow(SDL::WINDOW::win);

    LOG::INFO("Cleaning up done");
}

int devmodeManager() {
    // init
    if (DEVMODE::init() != 0) {
        LOG::INIT_ERR("Devmode couldnt be initialized");
        return -1;
    }

    LOG::INIT_SUCCESS("Devmode initialized and starting");

    DEVMODE::loop();

    if (DEVMODE::UI::checkBoxes.at(0).checked) {
        auto& res = PLAYER::resources;

        // amount of everything
        constexpr int amount = 1'000'000;

        // res
        res.clothes = amount;
        res.oil     = amount;
        res.steel   = amount;
        res.stone   = amount;
        res.wood    = amount;
        res.weapons = amount;
        res.money   = amount;

        PLAYER::citizen.citizen = amount;
        PLAYER::military.troops = amount;
    }

    LOG::INFO("Devmode stoped, starting Game");

    // set the window back to its original size
    SDL_SetWindowSize(SDL::WINDOW::win, SDL::WINDOW::scale.x, SDL::WINDOW::scale.y);
    SDL_SetWindowPosition(SDL::WINDOW::win, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED);
    SDL_SetWindowTitle(SDL::WINDOW::win, SDL::WINDOW::title);

    return 0;
}

// this func ends the game and saves the current map as an png
void createTestPNG() {
    SDL_Renderer* rend {SDL::WINDOW::rend};

    int width, height;
    SDL_QueryTexture(TERRAIN::LOD::LoD3, nullptr, nullptr, &width, &height);

    SDL_Surface* temp = SDL_CreateRGBSurfaceWithFormat(
        0,
        width,
        height,
        32,
        SDL_PIXELFORMAT_RGBA8888);
    if (temp == nullptr) {
        LOG::INIT_ERR("Failed to create surface");
    }

    SDL_SetRenderTarget(rend, TERRAIN::LOD::LoD3);
    SDL_RenderReadPixels(rend, nullptr, temp->format->format, temp->pixels, temp->pitch);

    IMG_SavePNG(temp, "docs/mapDesign/testFile5.png");

    SDL_FreeSurface(temp);
    cleanup();
    exit(0);
}

int main() {

    bool run {true};    // main game loop
    bool devMode {true}; // enable / disable the developer Mode
    SDL_Event event {};

    // |=============================|
    // |    Window Initialization    |
    // |=============================|

    // init the window
    if (SDL::WINDOW::init() != 0) {
        LOG::INIT_ERR("Failed to initialize SDL, aborting");
        return -1;
    }

    // |===============================|
    // |    Developer Mode Settings    |
    // |===============================|

    // developer mode (has its own rend and window)
    if (devMode) {
        if (devmodeManager() != 0)
            LOG::ERR("Devmode error, starting game init");
    }

    // |============================|
    // |    Reading Config Files    |
    // |============================|

    // reading config files for terrain systems
    SDL::MAIN::INIT::readTerrainConfig();

    // |=================|
    // |    Map Setup    |
    // |=================|

    // terrain init (new)
    SDL::MAIN::INIT::terrain();

    // generate random forests etc
    SDL::MAIN::INIT::subTerrain();

    // generate lods and minimaps
    SDL::MAIN::INIT::lod();

    // createTestPNG();

    // setup the player territory layer
    TERRITORY::setupLayer();

    // |=====================|
    // |    Building Init    |
    // |=====================|

    // buildings init
    if (SDL::MAIN::INIT::buildings() != 0) return -1;

    // |===============|
    // |    UI Init    |
    // |===============|

    // ui inits
    if (SDL::MAIN::INIT::ui() != 0) return -1;


    // total time review
    LOG::INFO("Init Done, total time took: " RED + std::to_string(SDL::MAIN::INIT::totalTime) + "ms");

    // |=================|
    // |    Game Loop    |
    // |=================|

    uint64_t lastFrame = SDL_GetPerformanceCounter();
    uint64_t newFrame = {};

    while (run) {

        // delta frame
        newFrame = SDL_GetPerformanceCounter();
        SDL::MAIN::deltaTime = (float)(newFrame - lastFrame) / (float)SDL_GetPerformanceFrequency();
        lastFrame = newFrame;

        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                run = false;
                break;
            }
        }

        SDL::MAIN::input(event);

        // Player Territory
        TERRITORY::updateTerritory();
        TERRITORY::updateLayer(SDL::MAIN::deltaTime);

        // Buildings
        BUILDING::FACTORY::update();
        BUILDING::CITY::update();
        BUILDING::MILITARYCAMP::update();

        SDL::MAIN::draw(event);

        std::this_thread::sleep_for(std::chrono::milliseconds(8));
    }

    cleanup();

    return 0;
}