#include <thread>

// sdl2
#include <SDL2/SDL.h>

// own classes
#include "../header/expansionShip.hpp"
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

    // returns 0 on success, -1 on error, 69 on closing the game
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

        // read out the devmode
        try {
            namespace DEV_UI = DEV_MODE::UI;

            if (DEV_UI::checkBoxes.at(0).checked) {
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

            if (DEV_UI::checkBoxes.at(1).checked) MAIN::makeTerrainPNG = true;
            if (DEV_UI::checkBoxes.at(2).checked) MAIN::startInMainMenu = true;
        }
        catch (std::exception& e) {
            LOG::ERR("Error reading the devmode checkboxes, check if the checkboxes exist: " + std::string(e.what()));
            return -1;
        }

        DEV_MODE::cleanup();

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
            return;
        }

        SDL_SetRenderTarget(rend, TERRAIN::LOD::LoD3);
        SDL_RenderReadPixels(rend, nullptr, temp->format->format, temp->pixels, temp->pitch);

        namespace fs = std::filesystem;

        const fs::path dir {"./docs/screenshots/"};

        if (!fs::exists(dir)) {
            LOG::WARN("Documents dir '" + std::string(dir) + "' doesnt exist, creating");

            try {
                fs::create_directories(dir);
            } catch (std::exception& e) {
                LOG::ERR("Couldnt create dir '" + std::string(dir) + "’: " + std::string(e.what()));
                return;
            }
        }

        if (!fs::is_directory(dir)) {
            LOG::ERR("Documents isnt a directory, cant create terrain picture");
            return;
        }

        int fileCount {};

        for (const auto& file : fs::directory_iterator(dir)) {
            if (file.is_regular_file()) {
                fileCount++;
            }
        }

        ++fileCount;

        if (fileCount >= 10) {
            LOG::WARN("over 10 terrain screenshots, i recommend to delete a few");
        }

        const std::string fileName {"terrainScreenshot-" + std::to_string(fileCount) + ".png"};

        IMG_SavePNG(temp, (std::string(dir) + fileName).c_str());

        SDL_FreeSurface(temp);
    }
}

// cleanup func
void MAIN::CORE::cleanup() {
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
    TTF_CloseFont(FONT::robotoMonoBold);

    // cleaning up all the buildings
    for (const auto& citys : BUILDING::CITY::citys) {
        SDL_DestroyTexture(citys.levelTex);
    }
    for (const auto& camps : BUILDING::MILITARYCAMP::camps) {
        SDL_DestroyTexture(camps.levelTex);
    }
    for (const auto& facs : BUILDING::FACTORY::factorys) {
        SDL_DestroyTexture(facs.levelTex);
    }
    for (const auto& docks : BUILDING::DOCKS::docks) {
        SDL_DestroyTexture(docks.levelTex);
    }

    SDL_DestroyRenderer(WINDOW::rend);
    SDL_DestroyWindow(WINDOW::win);

    LOG::INFO("Cleaning up done");
}

int main() {

    bool run {true};                // main game loop
    bool startInMainMenu {false};   // enable / disable the main menu uppon startup

    SDL_Event event {};

    // |=============================|
    // |    Window Initialization    |
    // |=============================|

    // init the window
    if (MAIN::WINDOW::init() != 0) {
        LOG::INIT_ERR("Failed to initialize CORE, aborting");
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
        else if (devReturn == 69) {
            LOG::INFO("Closing game");
            MAIN::CORE::cleanup();
            return 0;
        }
    }

    // |===================================|
    // |    Starting into the main menu    |
    // |===================================|

    // uses the renderer and same window
    if (startInMainMenu) {
        if (MAIN_MENU::loop(MAIN::WINDOW::rend, event) != 0) {
            LOG::INFO("Main menu called closing game");
            MAIN::CORE::cleanup();
            return 0;
        }
    }

    // |============================|
    // |    Reading Config Files    |
    // |============================|

    // reading config files for map systems
    if (MAIN::CORE::INIT::readTerrainConfig() != 0) {
        LOG::ERR("Failed while reading terrain config");
        MAIN::CORE::cleanup();
        return -1;
    }

    if (MAIN::CORE::INIT::readBuildingConfig() != 0) {
        LOG::ERR("Failed to read buildings config");
        MAIN::CORE::cleanup();
        return -1;
    }

    // |=================|
    // |    Map Setup    |
    // |=================|

    // map init (new)
    MAIN::CORE::INIT::terrain();

    // generate random forests etc
    MAIN::CORE::INIT::subTerrain();

    // generate lods and minimaps
    MAIN::CORE::INIT::lod();

    // creates an png of the maps texture
    if (MAIN::makeTerrainPNG) createTestPNG();

    // setup the player territory layer
    TERRITORY::setupLayer();

    // |=====================|
    // |    Building Init    |
    // |=====================|

    // buildings init
    if (MAIN::CORE::INIT::buildings() != 0) {
        MAIN::CORE::cleanup();
        return -1;
    }
    // |===============|
    // |    UI Init    |
    // |===============|

    // ui inits
    if (MAIN::CORE::INIT::ui() != 0) {
        MAIN::CORE::cleanup();
        return -1;
    }

    // expansion ship
    if (EXPANSION_SHIP::init() != 0) {
        MAIN::CORE::cleanup();
        return -1;
    }

    MAIN::CORE::INIT::makePlayerResources();

    // total time review
    LOG::INFO("Init Done, total time took: " RED + std::to_string(MAIN::CORE::INIT::totalTime) + "ms");

    // |=================|
    // |    Game Loop    |
    // |=================|

    uint64_t lastFrame = SDL_GetPerformanceCounter();
    uint64_t newFrame = {};

    while (run) {

        // delta frame
        newFrame = SDL_GetPerformanceCounter();
        MAIN::CORE::deltaTime = (float)(newFrame - lastFrame) / (float)SDL_GetPerformanceFrequency();
        lastFrame = newFrame;

        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                run = false;
                break;
            }
        }

        MAIN::CORE::input(event);

        // Player Territory
        TERRITORY::updateTerritory();
        TERRITORY::updateLayer(MAIN::CORE::deltaTime);

        // Buildings
        BUILDING::FACTORY::update();
        BUILDING::CITY::update();
        BUILDING::MILITARYCAMP::update();

        // Misc
        EXPANSION_SHIP::update();

        MAIN::CORE::RENDERING::manager(event);

        std::this_thread::sleep_for(std::chrono::milliseconds(8));
    }

    MAIN::CORE::cleanup();

    return 0;
}