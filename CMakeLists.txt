cmake_minimum_required(VERSION 4.3)
project(strategie_game)

set(CMAKE_CXX_STANDARD 20)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}")

find_package(SDL2 CONFIG REQUIRED)
find_package(SDL2_image REQUIRED CONFIG)
find_package(SDL2_ttf REQUIRED CONFIG)

add_executable(strategie_game

        # GAME LOOP RELATED
        gameloop/main.cpp
        gameloop/initFuncs.cpp
        gameloop/drawScene.cpp
        gameloop/inputFuncs.cpp
        gameloop/userinterface/uiFuncs.cpp
        gameloop/userinterface/tooltip.cpp
        gameloop/userinterface/toolSelect.cpp
        gameloop/userinterface/resourceOverview.cpp

        # MAIN HEADERS
        header/generalClasses.hpp
        header/UIClasses.hpp
        header/buildingsClasses.hpp
        header/generalFuncs.hpp
        header/terrain/terrainClasses.hpp
        header/devModeClasses.hpp
        header/debugLogging.hpp
        header/terrain/advTerrain.hpp

        # MAP RELATED
#        player/territory/territoryFuncss.cpp.bak
#        map/terrainFuncs.cpp.bak
        map/specializedFields/initSpecializedFields.cpp
        map/specializedFields/generateSpecializedFields.cpp
        map/advGen/baseGen.cpp
        map/advGen/waterGen.cpp
        map/advGen/desertGen.cpp
        map/advGen/mountainGen.cpp

        # PLAYER RELATED
  #      player/playerFuncs.cpp.bak
        player/building/factorysFuncs.cpp
        player/building/civilizationFuncs.cpp
        player/mining.cpp
        player/territory/setup.cpp
        player/territory/updateTerritory.cpp

        # DEV FUNCS
        dev/uiFuncsforDev.cpp
#        dev/readOutput.cpp.bak
        dev/developmentModeFuncs.cpp
        header/PlayerHeader.hpp
)

target_link_libraries(strategie_game PRIVATE
        SDL2::SDL2
        SDL2_image::SDL2_image
        SDL2_ttf::SDL2_ttf)