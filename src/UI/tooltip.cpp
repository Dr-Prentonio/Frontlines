//
// Created by tobias on 04.11.26.
//

#include "../header/misc/UIClasses.hpp"
#include "../header/misc/generalClasses.hpp"
#include "../header/map/terrainClasses.hpp"
#include "../header/toolbox/collision.hpp"
#include "../header/toolbox/mouse.hpp"
#include "glm/glm.hpp"

// |===============|
// |    Tooltip    |
// |===============|

void UI::TOOLTIP::surfaceMode(SDL_Renderer* rend) {

    glm::ivec2 pos {};
    SDL_GetMouseState(&pos.x, &pos.y);
    SDL_Rect drect {pos.x + 30, pos.y + 30, 0,0};

    SDL_SetRenderDrawColor(rend, 25, 25, 25, 200);

    Uint32 wrapLength {};

    // title surface
    SDL_Surface* boldTextSurface = TTF_RenderUTF8_Blended_Wrapped(
        FONTS::terminessBold,
        title.c_str(),
        {255,255,255, 255},
        wrapLength
    );
    if (!boldTextSurface) return;

    // text surface
    SDL_Surface* textSurface = TTF_RenderUTF8_Blended_Wrapped(
        FONTS::terminessNormal,
        text.c_str(),
        {255,255,255,255},
        wrapLength
        );
    if (!textSurface) return;

    // get width and height of title and text
    SDL_Texture* textTexture =  SDL_CreateTextureFromSurface(rend, textSurface);
    SDL_Texture* boldTextTexture = SDL_CreateTextureFromSurface(rend, boldTextSurface);

    int boldTextWidth {boldTextSurface->w};
    int boldTextHeight {boldTextSurface->h};

    int textWidth   {textSurface->w};
    int textHeight  {textSurface->h};

    SDL_FreeSurface(textSurface);
    SDL_FreeSurface(boldTextSurface);

    //
    // design
    //

    glm::ivec2 padding {5, 4};

    // background drect
    SDL_Rect bgRect {
        drect.x,
        drect.y,
        textWidth + (padding.x * 2),
        textHeight + (padding.y * 2) + 28
    };

    SDL_SetRenderDrawBlendMode(rend, SDL_BLENDMODE_BLEND);

    // background rect
    SDL_SetRenderDrawColor(rend, 25,25,25,200);
    SDL_RenderFillRect(rend, &bgRect);

    // Frame
    SDL_SetRenderDrawColor(rend, 100, 100, 100, 255);
    SDL_RenderDrawRect(rend, &bgRect);

    const SDL_Rect textDrect {
        .x = drect.x + padding.x,
        .y = drect.y + padding.y + 28,
        .w = textWidth,
        .h = textHeight
    };

    const SDL_Rect boldTextDrect {
        .x = drect.x + padding.x,
        .y = drect.y + padding.y,
        .w = boldTextWidth,
        .h = boldTextHeight
    };

    SDL_RenderCopy(rend, textTexture, nullptr, &textDrect);
    SDL_RenderCopy(rend, boldTextTexture, nullptr, &boldTextDrect);
    SDL_DestroyTexture(textTexture);
    SDL_DestroyTexture(boldTextTexture);
}

void UI::TOOLTIP::manager() {
    // we need to figure out if mouse is on map surface, flora, or buildings

    glm::ivec2 mouseGridPos = TOOLBOX::MOUSE::findMousePos() * ADV_TERRAIN::tileSize;

    // global vars
    std::string name {};
    std::string troopCost {};
    std::string ownerID {};

    // surface map layer (its on top cuz its always going to be true)
    [&]{
        // tooltip
        glm::ivec2 pos {};
        SDL_GetMouseState(&pos.x, &pos.y);

        // get index & type
        int index = TOOLBOX::MOUSE::findMouseIndex();
        if (index == -1) return;

        const auto& type = ADV_TERRAIN::mapTiles.at(index).type;

        // choose type
        switch (type) {
            case ADV_TERRAIN::TerrainType::DEEP_SEA:
                name = "Deep Sea Tile";
                troopCost = "-";
                break;
            case ADV_TERRAIN::TerrainType::SEA:
                name = "Sea Tile";
                troopCost = "-";
                break;
            case ADV_TERRAIN::TerrainType::SHORE:
                name = "Shore Tile";
                troopCost = "100";
                break;
            case ADV_TERRAIN::TerrainType::GRASS:
                name = "Grass Tile";
                troopCost = "75";
                break;
            case ADV_TERRAIN::TerrainType::TAIGA:
                name = "Taiga Tile";
                troopCost = "100";
                break;
            case ADV_TERRAIN::TerrainType::LOW_MOUNTAIN:
                name = "Low Mountain Tile";
                troopCost = "125";
                break;
            case ADV_TERRAIN::TerrainType::HIGH_MOUNTAIN:
                name = "High Mountain Tile";
                troopCost = "175";
                break;
            case ADV_TERRAIN::TerrainType::DESERT:
                name = "Desert Tile";
                troopCost = "125";
                break;
            case ADV_TERRAIN::TerrainType::SNOW:
                name = "Snow Tile";
                troopCost = "250";
                break;
            default:
                name = "err: unknown";
                break;
        }

        ownerID = std::to_string(TERRITORY::layer.at(index).ownerID);

        title = name;
        text = "Troop cost: " + troopCost + " | Owner: " + ownerID;
        enable = true;
    }();

    // foliage
    [&]{
        // lambda to check what tile is uses
        auto kniga = [mouseGridPos, name, troopCost, ownerID](const std::vector<SDL_Rect>& tiles, const std::string& title) {
            for (auto& check : tiles) {
                if (TOOLBOX::COLLISION::checkMouseCollision(mouseGridPos, check)) {
                    TOOLTIP::title = title;
                    text = name + " | Troop cost: " + troopCost + " | Owner: " + ownerID;
                    break;
                }
            }
        };

        kniga(TERRAIN::FOLIAGE::FOREST::forestTiles, "Forest"      );
        kniga(TERRAIN::FOLIAGE::COTTON::cottonTiles, "Cotton Field");
        kniga(TERRAIN::FOLIAGE::OIL::oilTiles,       "Oil Field"   );
        kniga(TERRAIN::FOLIAGE::STONE::stoneTiles,   "Rocky Hill"  );
    }();

    // factorys
    for (const auto factory : BUILDING::FACTORY::factorys) {
        // if click is inside an already existing building
        if (TOOLBOX::COLLISION::checkMouseCollision(mouseGridPos, factory.hitbox)) {

            std::string type {};

            using FacType = BUILDING::FACTORY::FactoryType;

            switch (factory.facType) {
                case FacType::clothing: type = "Clothing";  break;
                case FacType::wood:     type = "Wood";      break;
                case FacType::stone:    type = "Stone";     break;
                case FacType::steel:    type = "Steel";     break;
                case FacType::oil:      type = "Oil";       break;
                case FacType::weapon:   type = "Weapon";    break;
                default: type = "Unknown"; break;
            }

            title = "Factory";
            text = "Level: " + std::to_string(factory.level) + " | Type: " + type;
            enable = true;

            break;
        }
    }

    // citys
    for (const auto city : BUILDING::CITY::citys) {
        // if click is inside an already existing building
        if (TOOLBOX::COLLISION::checkMouseCollision(mouseGridPos, city.hitbox)) {
            title = "City";
            text = "Level: " + std::to_string(city.level) + " | Type: Building";
            enable = true;

            break;
        }
    }

    // military camps
    for (const auto camp : BUILDING::MILITARYCAMP::camps) {
        if (TOOLBOX::COLLISION::checkMouseCollision(mouseGridPos, camp.hitbox)) {
            title = "Military camp";
            text = "Level: " + std::to_string(camp.level) + " | Type: Building";
            enable = true;

            break;
        }
    }

    for (const auto dock : BUILDING::DOCKS::docks) {
        if (TOOLBOX::COLLISION::checkMouseCollision(mouseGridPos, dock.hitbox)) {
            title = "Sea Dock";
            text = "Level: - | Type: Building";
            enable = true;

            break;
        }
    }
}