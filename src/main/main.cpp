#include <thread>

// sdl2
#include <SDL2/SDL.h>

// own classes
#include "../header/misc/generalClasses.hpp"
#include "../header/player/buildingsClasses.hpp"
#include "../header/dev/devModeClasses.hpp"
#include "../header/dev/debugLogging.hpp"
#include "../header/misc/mainmenu.hpp"
#include "../header/map/terrainClasses.hpp"
#include "../header/toolbox/collision.hpp"
#include "../header/toolbox/tomlHelpers.hpp"

//
// GRR FOR loops Very VERRY bad grr
//

namespace {
    int devmodeManager() {
        // init
        if (DEV_MODE::init() != 0) {
            LOG::INIT_ERR("Devmode couldnt be initialized");
            return -1;
        }

        LOG::INIT_SUCCESS("Devmode initialized and starting");

        if (DEV_MODE::loop() != 0) {
            LOG::INFO("Devmode called closing, stoping");
            return 69;
        }

        if (DEV_MODE::UI::checkBoxes.at(0).checked) {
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
        SDL_SetWindowSize(MAIN::WINDOW::win, MAIN::WINDOW::scale.x, MAIN::WINDOW::scale.y);
        SDL_SetWindowPosition(MAIN::WINDOW::win, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED);
        SDL_SetWindowTitle(MAIN::WINDOW::win, MAIN::WINDOW::title.c_str());

        return 0;
    }

    // this func ends the game and saves the current map as an png
    void createTestPNG() {
        SDL_Renderer* rend {MAIN::WINDOW::rend};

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
    }
}

// cleanup func
void MAIN::MAIN::cleanup() {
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

    // free map icons
    SDL_DestroyTexture(TERRAIN::FOLIAGE::GENERAL::textures.cotton);
    SDL_DestroyTexture(TERRAIN::FOLIAGE::GENERAL::textures.spruce);
    SDL_DestroyTexture(TERRAIN::FOLIAGE::GENERAL::textures.oak);

    // free ui icons
    SDL_DestroyTexture(UI::TOOL::SELECT::textures.build);
    SDL_DestroyTexture(UI::TOOL::SELECT::textures.war);
    SDL_DestroyTexture(UI::TOOL::BUILDTOOL::textures.city);
    SDL_DestroyTexture(UI::TOOL::BUILDTOOL::textures.factory);

    // fonts
    namespace FONT = UI::FONTS;
    TTF_CloseFont(FONT::terminessNormal);
    TTF_CloseFont(FONT::terminessBold);
    TTF_CloseFont(FONT::terminessItalic);
    TTF_CloseFont(FONT::robotoMonoBold);

    SDL_DestroyRenderer(WINDOW::rend);
    SDL_DestroyWindow(WINDOW::win);

    LOG::INFO("Cleaning up done");
}

int main() {

    bool run {true};                // main game loop
    bool createMapPNG {false};      // enable / disable printing the map tex as an image
    bool startInMainMenu {false};   // enable / disable the main menu uppon startup

    SDL_Event event {};

    // |=============================|
    // |    Window Initialization    |
    // |=============================|

    // init the window
    if (MAIN::WINDOW::init() != 0) {
        LOG::INIT_ERR("Failed to initialize MAIN, aborting");
        return -1;
    }

    // |===============================|
    // |    Developer Mode Settings    |
    // |===============================|

    // developer mode (has its own rend and window)
    if (TOOLBOX::TOML::READ::int32(toml::parse_file("./config/general.toml"), "window.devMode", 0, true) == 1) {
        const int devReturn = devmodeManager();

        if (devReturn == -1) {
            LOG::ERR("Devmode error, starting game init");
        }

        if (devReturn == 69) {
            LOG::INFO("Closing game");
            MAIN::MAIN::cleanup();
            return 0;
        }
    }

    // |===================================|
    // |    Starting into the main menu    |
    // |===================================|

    // uses the renderer and same window
    if (startInMainMenu) {
        if (MAIN_MENU::loop() != 0) {
            LOG::INFO("Main menu called closing game");
            MAIN::MAIN::cleanup();
            return 0;
        }
    }

    // |============================|
    // |    Reading Config Files    |
    // |============================|

    // reading config files for map systems
    if (MAIN::MAIN::INIT::readTerrainConfig() != 0) {
        LOG::ERR("Failed while reading terrain config");
        MAIN::MAIN::cleanup();
        return -1;
    }

    // |=================|
    // |    Map Setup    |
    // |=================|

    // map init (new)
    MAIN::MAIN::INIT::terrain();

    // generate random forests etc
    MAIN::MAIN::INIT::subTerrain();

    // generate lods and minimaps
    MAIN::MAIN::INIT::lod();

    // creates an png of the maps texture
    if (createMapPNG) createTestPNG();

    // setup the player territory layer
    TERRITORY::setupLayer();

    // |=====================|
    // |    Building Init    |
    // |=====================|

    // buildings init
    if (MAIN::MAIN::INIT::buildings() != 0) return -1;

    // |===============|
    // |    UI Init    |
    // |===============|

    // ui inits
    if (MAIN::MAIN::INIT::ui() != 0) return -1;

    MAIN::MAIN::INIT::makePlayerResources();

    // total time review
    LOG::INFO("Init Done, total time took: " RED + std::to_string(MAIN::MAIN::INIT::totalTime) + "ms");

    // |=================|
    // |    Game Loop    |
    // |=================|

    uint64_t lastFrame = SDL_GetPerformanceCounter();
    uint64_t newFrame = {};

    while (run) {

        // delta frame
        newFrame = SDL_GetPerformanceCounter();
        MAIN::MAIN::deltaTime = (float)(newFrame - lastFrame) / (float)SDL_GetPerformanceFrequency();
        lastFrame = newFrame;

        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                run = false;
                break;
            }
        }

        MAIN::MAIN::input(event);

        // Player Territory
        TERRITORY::updateTerritory();
        TERRITORY::updateLayer(MAIN::MAIN::deltaTime);

        // Buildings
        BUILDING::FACTORY::update();
        BUILDING::CITY::update();
        BUILDING::MILITARYCAMP::update();

        MAIN::MAIN::draw(event);

        std::this_thread::sleep_for(std::chrono::milliseconds(8));
    }

    MAIN::MAIN::cleanup();

    return 0;
}