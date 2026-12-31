cmake_minimum_required(VERSION 4.2)
project(strategie_game)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}")

find_package(SDL2 CONFIG REQUIRED)
find_package(SDL2_image REQUIRED CONFIG)
find_package(SDL2_ttf REQUIRED CONFIG)

add_executable(strategie_game

        # MAIN
        src/init/readingConfig.cpp
        src/init/initFuncs.cpp
        src/main/main.cpp
        src/main/drawScene.cpp
        src/main/inputFuncs.cpp
        src/UI/uiFuncs.cpp
        src/UI/tooltip.cpp
        src/UI/toolSelect.cpp
        src/UI/resourceOverview.cpp
        src/mainmenu/draw.cpp
        src/mainmenu/input.cpp
        src/mainmenu/mainmenu.cpp

        # HEADERS
        src/header/misc/generalClasses.hpp
        src/header/misc/UIClasses.hpp
        src/header/player/buildingsClasses.hpp
        src/header/map/terrainClasses.hpp
        src/header/dev/devModeClasses.hpp
        src/header/dev/debugLogging.hpp
        src/header/map/advTerrain.hpp
        src/header/player/playerHeader.hpp
        src/header/toolbox/randomGen.hpp
        src/header/toolbox/collision.hpp
        src/header/toolbox/mouse.hpp
        src/header/toolbox/textureRelated.hpp
        src/header/toolbox/uncatagorized.hpp
        src/header/misc/mainmenu.hpp
        src/header/toolbox/tomlHelpers.hpp

        # MAP RELATED
        src/map/specializedFields/initSpecializedFields.cpp
        src/map/specializedFields/generateSpecializedFields.cpp
        src/map/advGen/baseGen.cpp
        src/map/advGen/waterGen.cpp
        src/map/advGen/desertGen.cpp
        src/map/advGen/mountainGen.cpp

        # PLAYER RELATED
        src/player/building/factorysFuncs.cpp
        src/player/building/civilizationFuncs.cpp
        src/player/mining.cpp
        src/player/territory/setup.cpp
        src/player/territory/updateTerritory.cpp

        # DEV FUNCS
        src/dev/uiFuncsforDev.cpp
        src/dev/developmentModeFuncs.cpp
        src/dev/toolboxFuncs.cpp
        src/player/building/seaport.cpp
        src/UI/debugOverview.cpp
        src/header/expansionShip.hpp
        src/player/expansionShip.cpp

        # unsorted
)

target_link_libraries(strategie_game PRIVATE
        SDL2::SDL2
        SDL2_image::SDL2_image
        SDL2_ttf::SDL2_ttf
)