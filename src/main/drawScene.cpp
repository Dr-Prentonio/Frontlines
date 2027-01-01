#include <map>

#include "../header/expansionShip.hpp"
#include "../header/misc/generalClasses.hpp"
#include "../header/misc/UIClasses.hpp"
#include "../header/player/buildingsClasses.hpp"
#include "../header/map/advTerrain.hpp"
#include "../header/map/terrainClasses.hpp"
#include "../header/toolbox/uncatagorized.hpp"

void MAIN::CORE::RENDERING::ship(const SDL_Rect &mapOffset, SDL_Renderer* rend) {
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

        // debug rendering view
        if (DEBUG::debugRendering) {
            const SDL_Rect origin =
                TOOLBOX::DEFAULT::screenSpaceMapping((SDL_Rect){.x = ship.currentPos.x, .y = ship.currentPos.y}, mapOffset);
            const SDL_Rect target =
                TOOLBOX::DEFAULT::screenSpaceMapping((SDL_Rect){.x = ship.targetPos.x, .y = ship.targetPos.y}, mapOffset);
            const SDL_Rect optTarget =
                TOOLBOX::DEFAULT::screenSpaceMapping((SDL_Rect){.x = ship.dodgeVector.x + ship.currentPos.x, .y = ship.dodgeVector.y + ship.currentPos.y}, mapOffset);

            // ship -> target
            SDL_SetRenderDrawColor(rend, 255, 0, 0, 255);
            SDL_RenderDrawLine(rend,
                origin.x, origin.y,
                target.x, target.y);

            // ship -> dodge vector
            SDL_SetRenderDrawColor(rend, 255, 0, 255, 255);
            SDL_RenderDrawLine(rend,
                origin.x, origin.y,
                optTarget.x, optTarget.y);

            // rays
            for (const auto& ray : ship.raycast) {
                SDL_Rect rayRect = TOOLBOX::DEFAULT::screenSpaceMapping((SDL_Rect){.x = ray.targetPos.x, .y = ray.targetPos.y}, mapOffset);

                if (ray.hasHit) SDL_SetRenderDrawColor(rend, 0, 255, 0, 255);
                else SDL_SetRenderDrawColor(rend, 255, 0, 0, 255);

                SDL_RenderDrawLine(rend,
                    rayRect.x, rayRect.y,
                    origin.x, origin.y);
            }
        }
    }
}

void MAIN::CORE::RENDERING::buildings(const SDL_Rect &mapOffset, SDL_Renderer *rend) {
    // Player Factory Texture
    for (const auto factory : BUILDING::FACTORY::factorys) {
        SDL_Rect temp = TOOLBOX::DEFAULT::screenSpaceMapping(factory.facRect, mapOffset);
        SDL_RenderCopy(rend, factory.facTex, nullptr, &temp);

        if (DEBUG::debugRendering) {
            SDL_SetRenderDrawColor(rend, 255, 0, 0, 255);
            temp = TOOLBOX::DEFAULT::screenSpaceMapping(factory.hitbox, mapOffset);
            TOOLBOX::DEFAULT::drawBorder(temp, 3);
        }

        temp = TOOLBOX::DEFAULT::screenSpaceMapping(factory.levelRect, mapOffset);
        SDL_RenderCopy(rend, factory.levelTex, nullptr, &temp);
    }

    // Player City Texture
    for (const auto city : BUILDING::CITY::citys) {
        SDL_Rect temp = TOOLBOX::DEFAULT::screenSpaceMapping(city.rect, mapOffset);
        SDL_RenderCopy(rend, BUILDING::CITY::cityTex, nullptr, &temp);

        if (DEBUG::debugRendering) {
            SDL_SetRenderDrawColor(rend, 255, 0, 0, 255);
            temp = TOOLBOX::DEFAULT::screenSpaceMapping(city.hitbox, mapOffset);
            TOOLBOX::DEFAULT::drawBorder(temp, 3);
        }

        temp = TOOLBOX::DEFAULT::screenSpaceMapping(city.levelRect, mapOffset);
        SDL_RenderCopy(rend, city.levelTex, nullptr, &temp);
    }

    // Player Military camp Texture
    for (const auto camp : BUILDING::MILITARYCAMP::camps) {
        SDL_Rect temp = TOOLBOX::DEFAULT::screenSpaceMapping(camp.rect, mapOffset);
        SDL_RenderCopy(rend, BUILDING::MILITARYCAMP::campTex, nullptr, &temp);

        if (DEBUG::debugRendering) {
            SDL_SetRenderDrawColor(rend, 255, 0, 0, 255);
            temp = TOOLBOX::DEFAULT::screenSpaceMapping(camp.hitbox, mapOffset);
            TOOLBOX::DEFAULT::drawBorder(temp, 3);
        }

        temp = TOOLBOX::DEFAULT::screenSpaceMapping(camp.levelRect, mapOffset);
        SDL_RenderCopy(rend, camp.levelTex, nullptr, &temp);
    }

    // Seadocks textures
    for (const auto& dock : BUILDING::DOCKS::docks) {
        SDL_Rect temp = TOOLBOX::DEFAULT::screenSpaceMapping(dock.rect, mapOffset);
        SDL_RenderCopy(rend, BUILDING::DOCKS::docksTex, nullptr, &temp);

        if (DEBUG::debugRendering) {
            SDL_SetRenderDrawColor(rend, 255, 0, 0, 255);
            temp = TOOLBOX::DEFAULT::screenSpaceMapping(dock.hitbox, mapOffset);
            TOOLBOX::DEFAULT::drawBorder(temp, 3);
        }
    }
}

void MAIN::CORE::RENDERING::manager(SDL_Event &e) {
    const float playerZoom {PLAYER::zoom};

    // window size and renderer
    const glm::ivec2& windowScale {WINDOW::scale};
    SDL_Renderer* rend {WINDOW::rend};

    SDL_RenderClear(rend);

    // use drect only for textures that have the world size such as
    // map tex or the player level tex
    SDL_Rect mapOffset {
        .x = static_cast<int>(PLAYER::camOffset.x * playerZoom),
        .y = static_cast<int>(PLAYER::camOffset.y * playerZoom),
        .w = static_cast<int>(0.1 * (ADV_TERRAIN::sizeOfMapTexture.x * playerZoom)),
        .h = static_cast<int>(0.1 * (ADV_TERRAIN::sizeOfMapTexture.y * playerZoom))
    };

    // player cant escape the map
    if (PLAYER::camOffset.x > 0) {
        mapOffset.x = 0;
        PLAYER::touchesBorderLeft = true;
    } else PLAYER::touchesBorderLeft = false;

    if (PLAYER::camOffset.y > 0) {
        mapOffset.y = 0;
        PLAYER::touchesBorderTop = true;
    } else PLAYER::touchesBorderTop = false;

    if (mapOffset.x < windowScale.x - mapOffset.w) {
        mapOffset.x = windowScale.x - mapOffset.w;
        PLAYER::touchesBorderRight = true;
    } else PLAYER::touchesBorderRight = false;

    if (mapOffset.y < windowScale.y - mapOffset.h) {
        mapOffset.y = windowScale.y - mapOffset.h;
        PLAYER::touchesBorderBottom = true;
    } else PLAYER::touchesBorderBottom = false;

    // |====================|
    // |    Static Layer    |
    // |––––––––––––––––––––|
    // |    Terrain LoDs    |
    // |====================|

    // player zoom 1.0f - 8.0f (level of detail)
    if (playerZoom <= 2.0f)         SDL_RenderCopy(rend, TERRAIN::LOD::LoD3, nullptr, &mapOffset);
    else if (playerZoom <= 4.0f)    SDL_RenderCopy(rend, TERRAIN::LOD::LoD2, nullptr, &mapOffset);
    else                            SDL_RenderCopy(rend, TERRAIN::LOD::LoD1, nullptr, &mapOffset);


    // |===============================|
    // |            LAYER 2            |
    // |===============================|

    // Player Territory Texture
    SDL_RenderCopy(rend, TERRITORY::layerTexture,   nullptr, &mapOffset);

    // Misc
    ship(mapOffset, rend);
    buildings(mapOffset, rend);

    // |===============================|
    // |            LAYER 3            |
    // |===============================|

    UI::UIManager(rend, e);

    SDL_RenderPresent(rend);
}
