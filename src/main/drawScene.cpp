#include <map>

#include "../header/expansionShip.hpp"
#include "../header/misc/generalClasses.hpp"
#include "../header/misc/UIClasses.hpp"
#include "../header/player/buildingsClasses.hpp"
#include "../header/map/advTerrain.hpp"
#include "../header/map/terrainClasses.hpp"
#include "../header/toolbox/uncatagorized.hpp"

// TODO: Split this long function into smaller sub funcs
// TODO: add as a debug option (with the f1 debug menu) that hitboxes are shown
void MAIN::MAIN::draw(SDL_Event &e) {
    float playerZoom {PLAYER::zoom};

    // window size and renderer
    const glm::ivec2& windowScale {WINDOW::scale};
    SDL_Renderer* rend {WINDOW::rend};

    SDL_RenderClear(rend);

    // use drect only for textures that have the world size such as
    // map tex or the player level tex
    SDL_Rect mapOffset {
        static_cast<int>(PLAYER::camOffset.x * playerZoom),
        static_cast<int>(PLAYER::camOffset.y * playerZoom),
        static_cast<int>(0.1 * (ADV_TERRAIN::sizeOfMapTexture.x * playerZoom)),
        static_cast<int>(0.1 * (ADV_TERRAIN::sizeOfMapTexture.y * playerZoom))
    };

    // player cant escape the map
    if (PLAYER::camOffset.x > 0) {
        mapOffset.x = 0; PLAYER::touchesBorderLeft = true;
    }
    else PLAYER::touchesBorderLeft = false;

    if (PLAYER::camOffset.y > 0) {
        mapOffset.y = 0; PLAYER::touchesBorderTop = true;
    }
    else PLAYER::touchesBorderTop = false;

    if (mapOffset.x < windowScale.x - mapOffset.w) {
        mapOffset.x = windowScale.x - mapOffset.w;
        PLAYER::touchesBorderRight = true;
    }
    else PLAYER::touchesBorderRight = false;

    if (mapOffset.y < windowScale.y - mapOffset.h) {
        mapOffset.y = windowScale.y - mapOffset.h;
        PLAYER::touchesBorderBottom = true;
    }
    else PLAYER::touchesBorderBottom = false;

    // |====================|
    // |    Static Layer    |
    // |––––––––––––––––––––|
    // |    Terrain LoDs    |
    // |====================|

    // player zoom 1.0f - 8.0f (level of detail)
    if (playerZoom <= 2.0f)         SDL_RenderCopy(rend, TERRAIN::LOD::LoD3, nullptr, &mapOffset);
    else if (playerZoom <= 4.0f)    SDL_RenderCopy(rend, TERRAIN::LOD::LoD2, nullptr, &mapOffset);
    else                            SDL_RenderCopy(rend, TERRAIN::LOD::LoD1, nullptr, &mapOffset);


    // |===========================|
    // |          LAYER 2          |
    // |===========================|

    // Player Territory Texture
    SDL_RenderCopy(rend, TERRITORY::layerTexture,   nullptr, &mapOffset);

    // Player Factory Texture
    for (const auto factory : BUILDING::FACTORY::factorys) {
        SDL_Rect temp {};

        temp = TOOLBOX::DEFAULT::screenSpaceMapping(factory.facRect, mapOffset);
        SDL_RenderCopy(rend, factory.facTex, nullptr, &temp);

        temp = TOOLBOX::DEFAULT::screenSpaceMapping(factory.levelRect, mapOffset);
        SDL_RenderCopy(rend, factory.levelTex, nullptr, &temp);
    }

    // Player City Texture
    for (const auto city : BUILDING::CITY::citys) {
        SDL_Rect temp {};

        temp = TOOLBOX::DEFAULT::screenSpaceMapping(city.rect, mapOffset);
        SDL_RenderCopy(rend, BUILDING::CITY::cityTex, nullptr, &temp);

        temp = TOOLBOX::DEFAULT::screenSpaceMapping(city.levelRect, mapOffset);
        SDL_RenderCopy(rend, city.levelTex, nullptr, &temp);
    }

    // Player Military camp Texture
    for (const auto camp : BUILDING::MILITARYCAMP::camps) {
        SDL_Rect temp {};

        temp = TOOLBOX::DEFAULT::screenSpaceMapping(camp.rect, mapOffset);
        SDL_RenderCopy(rend, BUILDING::MILITARYCAMP::campTex, nullptr, &temp);

        temp = TOOLBOX::DEFAULT::screenSpaceMapping(camp.levelRect, mapOffset);
        SDL_RenderCopy(rend, camp.levelTex, nullptr, &temp);
    }

    // Seadocks textures
    for (const auto& dock : BUILDING::DOCKS::docks) {
        SDL_Rect temp = TOOLBOX::DEFAULT::screenSpaceMapping(dock.rect, mapOffset);
        SDL_RenderCopy(rend, BUILDING::DOCKS::docksTex, nullptr, &temp);
    }

    for (const auto& ship : EXPANSION_SHIP::ships) {
        namespace SHIP = EXPANSION_SHIP;

        SDL_Rect pos {
            .x = ship.currentPos.x - SHIP::textureSize.x / 2,
            .y = ship.currentPos.y - SHIP::textureSize.y / 2,
            .w = SHIP::textureSize.x,
            .h = SHIP::textureSize.y
        };

        SDL_Rect temp = TOOLBOX::DEFAULT::screenSpaceMapping(pos, mapOffset);
        SDL_RenderCopy(rend, SHIP::shipSprite, &SHIP::sRect[static_cast<int>(ship.rotation)], &temp);

        // debug view
        if (DEBUG::debugRendering) {
            SDL_Rect line1 = TOOLBOX::DEFAULT::screenSpaceMapping((SDL_Rect){.x = ship.currentPos.x, .y = ship.currentPos.y}, mapOffset);
            SDL_Rect line2 = TOOLBOX::DEFAULT::screenSpaceMapping((SDL_Rect){.x = ship.targetPos.x, .y = ship.targetPos.y}, mapOffset);
            SDL_Rect line3 = TOOLBOX::DEFAULT::screenSpaceMapping((SDL_Rect){.x = ship.dodgeVector.x + ship.currentPos.x, .y = ship.dodgeVector.y + ship.currentPos.y}, mapOffset);

            SDL_SetRenderDrawColor(rend, 255, 0, 0, 255);

            // ship -> target
            SDL_RenderDrawLine(rend,
                line1.x, line1.y,
                line2.x, line2.y);

            SDL_SetRenderDrawColor(rend, 255, 0, 255, 255);

            // ship -> dodge vector
            SDL_RenderDrawLine(rend,
                line1.x, line1.y,
                line3.x, line3.y);

            // rays
            for (const auto& ray : ship.raycast) {
                SDL_Rect rayRect = TOOLBOX::DEFAULT::screenSpaceMapping((SDL_Rect){.x = ray.targetPos.x, .y = ray.targetPos.y}, mapOffset);

                if (ray.hasHit) SDL_SetRenderDrawColor(rend, 0, 255, 0, 255);
                else SDL_SetRenderDrawColor(rend, 255, 0, 0, 255);

                SDL_RenderDrawLine(rend,
                    rayRect.x, rayRect.y,
                    line1.x, line1.y);
            }
        }
    }

    //
    // LAYER 3
    //

    UI::UIManager(rend, e);

    SDL_RenderPresent(rend);
}
