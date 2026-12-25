//
// Created by tobias on 09.11.26.
//

#include "../header/dev/debugLogging.hpp"
#include "../header/misc/UIClasses.hpp"
#include "../header/misc/generalClasses.hpp"
#include "../header/toolbox/collision.hpp"
#include "../header/toolbox/textureRelated.hpp"
#include "../header/toolbox/uncatagorized.hpp"

// TODO: improve func (eg color managment)
void UI::TOOL::mouseAction(const SDL_Rect& collisionRect, bool& clickState, Uint32& timer, SDL_Event& e) {
    SDL_Renderer *rend {MAIN::WINDOW::rend};

    // get colors
    constexpr SDL_Color hover     {COLORS::mouseHover};
    constexpr SDL_Color clicked   {COLORS::mouseClick};
    constexpr SDL_Color base      {COLORS::borderColor};

    static glm::ivec2 mousePos;
    SDL_GetMouseState(&mousePos.x, &mousePos.y);

    // cooldown bs
    constexpr Uint32 cooldown {200};
    Uint32 time = SDL_GetTicks();   // btw SDL_GetTicks only works for ~49 days until the intiger gets to big

    // mouse-hover or mouse click
    if (TOOLBOX::COLLISION::checkMouseCollision(mousePos, collisionRect)) {
        SDL_SetRenderDrawColor(rend, hover.r, hover.g, hover.b, hover.a);

        // mouse Press
        if (e.type == SDL_MOUSEBUTTONDOWN && time - timer >= cooldown) {
            if (e.button.button == SDL_BUTTON_LEFT) {
                SDL_SetRenderDrawColor(rend, clicked.r, clicked.g, clicked.b, clicked.a);

                clickState = !clickState;
            }

            timer = time;
        }

        SDL_RenderFillRect(rend, &collisionRect);

        // change back to normal fill color
        SDL_SetRenderDrawColor(rend, base.r, base.g, base.b, base.a);
    }
}

// |===================|
// |    Tool select    |
// |===================|

// initialize textures
int UI::TOOL::SELECT::init() {
    if (TOOLBOX::TEX_RELATED::loadTexture(textures.build, "assets/Icon/UI/hammer.png")   != 0 or
        TOOLBOX::TEX_RELATED::loadTexture(textures.war, "assets/Icon/UI/swords.png")     != 0 or
        TOOLBOX::TEX_RELATED::loadTexture(textures.mine, "assets/Icon/UI/pickaxe.png")   != 0) return -1;

    LOG::INIT_SUCCESS("loaded all tex");
    return 0;
}

// func for rendering the tool select menu bar
void UI::TOOL::SELECT::drawBar(SDL_Event &e) {
    SDL_Renderer* rend {MAIN::WINDOW::rend};

    // colors are here defined
    constexpr SDL_Color bgColor  {COLORS::baseColor};
    constexpr SDL_Color bgBorder {COLORS::borderColor};
    constexpr SDL_Color hover    {COLORS::mouseHover};
    constexpr SDL_Color clicked  {COLORS::mouseClick};

    static SDL_Rect lastIconRect {};

    // background rect
    bgRect = {
        10,
        MAIN::WINDOW::scale.y / 2 - 125,
        75,
        lastIconRect.y - bgRect.y + lastIconRect.h + 5
    };

    // Draws background rect with a border
    SDL_SetRenderDrawColor(rend, bgColor.r, bgColor.g, bgColor.b, bgColor.a);
    SDL_RenderFillRect(rend, &bgRect);

    // Border
    SDL_SetRenderDrawColor(rend, bgBorder.r, bgBorder.g, bgBorder.b, bgBorder.a);

    TOOLBOX::DEFAULT::drawBorder(bgRect, 3);

    // check for mouse
    glm::ivec2 mousePos {};
    SDL_GetMouseState(&mousePos.x, &mousePos.y);



    // also changes index
    auto mouseState = [e, rend, mousePos](const SDL_Rect& rect, const ToolIndex newIndex) {
        if (TOOLBOX::COLLISION::checkMouseCollision(mousePos, rect)) {

            // if the mouse hovers over the button
            SDL_SetRenderDrawColor(rend, hover.r, hover.g, hover.b, hover.a);

            if (e.type == SDL_MOUSEBUTTONDOWN) {
                if (e.button.button == SDL_BUTTON_LEFT) {
                    SDL_SetRenderDrawColor(rend, clicked.r, clicked.g, clicked.b, clicked.a);

                    index = newIndex;
                }
            }

            SDL_RenderFillRect(rend, &rect);

            // change back to normal fill color
            SDL_SetRenderDrawColor(rend, bgBorder.r, bgBorder.g, bgBorder.b, bgBorder.a);
        }
    };



    // build icon
    static const SDL_Rect buildIconRect {
        bgRect.x + 5,
        bgRect.y + 5,
        bgRect.w - 10,
        bgRect.w - 10
    };

    mouseState(buildIconRect, ToolIndex::build);

    SDL_RenderCopy(rend, textures.build, nullptr, &buildIconRect);
    SDL_RenderDrawRect(rend, &buildIconRect);



    // sword icon
    static const SDL_Rect swordIconRect {
        bgRect.x + 5,
        buildIconRect.y + buildIconRect.h + 5,
        bgRect.w - 10,
        bgRect.w - 10
    };

    mouseState(swordIconRect, ToolIndex::war);

    SDL_RenderCopy(rend, textures.war, nullptr, &swordIconRect);
    SDL_RenderDrawRect(rend, &swordIconRect);



    // mining icon
    static const SDL_Rect miningIconRect {
        bgRect.x + 5,
        swordIconRect.y + swordIconRect.h + 5,
        bgRect.w - 10,
        bgRect.w - 10
    };

    lastIconRect.y = miningIconRect.y;
    lastIconRect.h = miningIconRect.h;

    mouseState(miningIconRect, ToolIndex::mine);

    SDL_RenderCopy(rend, textures.mine, nullptr, &miningIconRect);
    SDL_RenderDrawRect(rend, &miningIconRect);
}

// |==================|
// |    Build tool    |
// |==================|

int UI::TOOL::BUILDTOOL::init() {
    if (TOOLBOX::TEX_RELATED::loadTexture(textures.factory, "assets/Icon/UI/factoryBuild.png")   != 0 or
        TOOLBOX::TEX_RELATED::loadTexture(textures.city, "assets/Icon/UI/cityBuild.png")         != 0) return -1;

    LOG::INIT_SUCCESS("Successfully inited textures");
    return 0;
}

// func for selection
void UI::TOOL::BUILDTOOL::draw(SDL_Event &e) {
    SDL_Renderer* rend {MAIN::WINDOW::rend};

    // color definition
    constexpr SDL_Color bgColor  {COLORS::baseColor};
    constexpr SDL_Color bgBorder {COLORS::borderColor};

    // offset of icons to everything
    constexpr int offset {5};

    // used fo base rect calc
    static SDL_Rect lastRect {};

    // base
    baseRect = {
        .x = 10,
        .y = MAIN::WINDOW::scale.y - 10 - 80,
        .w = lastRect.x - baseRect.x + lastRect.w + offset * 2,
        .h = 80
    };

    SDL_SetRenderDrawColor(rend, bgColor.r, bgColor.g, bgColor.b, bgColor.a);
    SDL_RenderFillRect(rend, &baseRect);

    // draw border
    SDL_SetRenderDrawColor(rend, bgBorder.r, bgBorder.g, bgBorder.b, bgBorder.a);

    TOOLBOX::DEFAULT::drawBorder(baseRect, 3);

    // |=============|
    // |    Icons    |
    // |=============|

    // actually your are meant to use since
    // C++20 these designated initializer
    // and i have to admit theyre kinda clean
    // but its so much more type work and
    // if you rename one variable, god have mercy

    const SDL_Rect facBorderRect {
        .x = baseRect.x + offset * 2,
        .y = baseRect.y + offset,
        .w = baseRect.h - offset * 2,
        .h = baseRect.h - offset * 2
    };

    const SDL_Rect facIconRect {
        .x = facBorderRect.x + offset,
        .y = facBorderRect.y + offset,
        .w = facBorderRect.w - offset * 2,
        .h = facBorderRect.h - offset * 2
    };

    // Render frame
    TOOLBOX::DEFAULT::drawBorder(facBorderRect, 2);

    static bool facBool {};
    static Uint32 facTime {};
    mouseAction(facBorderRect, facBool, facTime, e);
    SUBPANEL::enableFactory = facBool;

    // render icon
    SDL_RenderCopy(rend, textures.factory, nullptr, &facIconRect);



    const SDL_Rect cityBorderRect {
        .x = facIconRect.x + facIconRect.w + offset * 2,
        .y = baseRect.y + offset,
        .w = baseRect.h - offset * 2,
        .h = baseRect.h - offset * 2
    };

    const SDL_Rect cityIconRect {
        .x = cityBorderRect.x + offset,
        .y = cityBorderRect.y + offset,
        .w = cityBorderRect.w - offset * 2,
        .h = cityBorderRect.h - offset * 2
    };

    TOOLBOX::DEFAULT::drawBorder(cityBorderRect, 2);

    static bool cityBool {};
    static Uint32 cityTime {};
    mouseAction(cityBorderRect, cityBool, cityTime, e);
    SUBPANEL::enableCity = cityBool;

    SDL_RenderCopy(rend, textures.city, nullptr, &cityIconRect);


    
    const SDL_Rect militaryBorderRect {
        .x = cityIconRect.x + cityIconRect.w + offset * 2,
        .y = baseRect.y + offset,
        .w = baseRect.h - offset * 2,
        .h = baseRect.h - offset * 2
    };

    const SDL_Rect militaryIconRect {
        .x = militaryBorderRect.x + offset,
        .y = militaryBorderRect.y + offset,
        .w = militaryBorderRect.w - offset * 2,
        .h = militaryBorderRect.h - offset * 2
    };

    TOOLBOX::DEFAULT::drawBorder(militaryBorderRect, 2);

    static bool militaryBool {};
    static Uint32 militaryTime {};
    mouseAction(militaryBorderRect, militaryBool, militaryTime, e);

    SDL_RenderCopy(rend, BUILDING::MILITARYCAMP::campTex, nullptr, &militaryIconRect);



    const SDL_Rect dockBorderRect {
        .x = militaryIconRect.x + militaryIconRect.w + offset * 2,
        .y = baseRect.y + offset,
        .w = baseRect.h - offset * 2,
        .h = baseRect.h - offset * 2
    };

    const SDL_Rect dockIconRect {
        .x = dockBorderRect.x + offset,
        .y = dockBorderRect.y + offset,
        .w = dockBorderRect.w - offset * 2,
        .h = dockBorderRect.h - offset * 2
    };

    lastRect = dockBorderRect;

    TOOLBOX::DEFAULT::drawBorder(dockBorderRect, 2);
    static bool dockBool {};
    static Uint32 dockTime {};
    mouseAction(dockBorderRect, dockBool, dockTime, e);

    SDL_RenderCopy(rend, BUILDING::DOCKS::docksTex, nullptr, &dockIconRect);





    // selection part
    if (SUBPANEL::enableFactory) {
        cityBool        = false;
        militaryBool    = false;
        dockBool        = false;
        SUBPANEL::drawFactorySub(e);
    }
    if (SUBPANEL::enableCity) {
        facBool         = false;
        militaryBool    = false;
        dockBool        = false;
        SUBPANEL::drawCitySub(e);
    }
    if (militaryBool) {
        cityBool        = false;
        facBool         = false;
        dockBool        = false;
        BUILDING::uiBuildingIndex = 8;
    }
    if (dockBool) {
        facBool         = false;
        militaryBool    = false;
        cityBool        = false;
        BUILDING::uiBuildingIndex = 9;
    }
}

// factory build tool selection menu
void UI::TOOL::BUILDTOOL::SUBPANEL::drawFactorySub(SDL_Event &e) {
    SDL_Renderer* rend {MAIN::WINDOW::rend};

    constexpr SDL_Color bgColor  {COLORS::baseColor};
    constexpr SDL_Color bgBorder {COLORS::borderColor};

    static const SDL_Rect baseRect {
        BUILDTOOL::baseRect.x + BUILDTOOL::baseRect.w + 50,
        BUILDTOOL::baseRect.y,
        (5 + (BUILDTOOL::baseRect.h - 10)) * 6 + 5, // calcs the exact width needed
        BUILDTOOL::baseRect.h
    };

    SDL_SetRenderDrawColor(rend, bgColor.r, bgColor.g, bgColor.b, bgColor.a);
    SDL_RenderFillRect(rend, &baseRect);
    SDL_SetRenderDrawColor(rend, bgBorder.r, bgBorder.g, bgBorder.b, bgBorder.a);
    SDL_RenderDrawRect(rend, &baseRect);

    // ICONS

    static Uint32 time {};

    // clothing icon
    static SDL_Rect clothIcon {
        baseRect.x + 5,
        baseRect.y + 5,
        baseRect.h - 10,
        baseRect.h - 10
    };

    bool clothBool {};
    mouseAction(clothIcon, clothBool, time, e);
    if (clothBool) BUILDING::uiBuildingIndex = 1;
    SDL_RenderCopy(rend, BUILDING::FACTORY::icons.clothingTex, nullptr, &clothIcon);

    // wood icon
    static SDL_Rect woodIcon {
        clothIcon.x + clothIcon.w + 5,
        baseRect.y + 5,
        baseRect.h - 10,
        baseRect.h - 10
    };

    bool woodBool {};
    mouseAction(woodIcon, woodBool, time, e);
    if (woodBool) BUILDING::uiBuildingIndex = 2;
    SDL_RenderCopy(rend, BUILDING::FACTORY::icons.woodTex, nullptr, &woodIcon);

    // stone icon
    static SDL_Rect stoneIcon {
        woodIcon.x + woodIcon.w + 5,
        baseRect.y + 5,
        baseRect.h - 10,
        baseRect.h - 10
    };

    bool stoneBool {};
    mouseAction(stoneIcon, stoneBool, time, e);
    if (stoneBool) BUILDING::uiBuildingIndex = 3;
    SDL_RenderCopy(rend, BUILDING::FACTORY::icons.stoneTex, nullptr, &stoneIcon);

    // steal icon
    static SDL_Rect steelIcon {
        stoneIcon.x + stoneIcon.w + 5,
        baseRect.y + 5,
        baseRect.h - 10,
        baseRect.h - 10
    };

    bool steelBool {};
    mouseAction(steelIcon, steelBool, time, e);
    if (steelBool) BUILDING::uiBuildingIndex = 4;
    SDL_RenderCopy(rend, BUILDING::FACTORY::icons.steelTex, nullptr, &steelIcon);

    // oil icon
    static SDL_Rect oilIcon {
        steelIcon.x + steelIcon.w + 5,
        baseRect.y + 5,
        baseRect.h - 10,
        baseRect.h - 10
    };

    bool oilBool {};
    mouseAction(oilIcon, oilBool, time, e);
    if (oilBool) BUILDING::uiBuildingIndex = 5;
    SDL_RenderCopy(rend, BUILDING::FACTORY::icons.oilTex, nullptr, &oilIcon);

    // weapon icon
    static SDL_Rect weaponIcon {
        oilIcon.x + oilIcon.w + 5,
        baseRect.y + 5,
        baseRect.h - 10,
        baseRect.h - 10
    };

    bool weaponBool {};
    mouseAction(weaponIcon, weaponBool, time, e);
    if (weaponBool) BUILDING::uiBuildingIndex = 6;
    SDL_RenderCopy(rend, BUILDING::FACTORY::icons.weaponTex, nullptr, &weaponIcon);
}

// city build tool selection menu
void UI::TOOL::BUILDTOOL::SUBPANEL::drawCitySub(SDL_Event &e) {
    SDL_Renderer* rend = MAIN::WINDOW::rend;

    static const SDL_Rect baseRect {
        BUILDTOOL::baseRect.x + BUILDTOOL::baseRect.w + 50,
        BUILDTOOL::baseRect.y,
        (5 + (BUILDTOOL::baseRect.h - 10)) * 2 + 5, // calcs the exact width needed
        BUILDTOOL::baseRect.h
    };

    constexpr SDL_Color bgColor  {COLORS::baseColor};
    constexpr SDL_Color bgBorder {COLORS::borderColor};

    SDL_SetRenderDrawColor(rend, bgColor.r, bgColor.g, bgColor.b, bgColor.a);
    SDL_RenderFillRect(rend, &baseRect);
    SDL_SetRenderDrawColor(rend, bgBorder.r, bgBorder.g, bgBorder.b, bgBorder.a);
    SDL_RenderDrawRect(rend, &baseRect);

    // ICONS

    static Uint32 time {};

    // clothing icon
    static SDL_Rect cityIcon {
        baseRect.x + 5,
        baseRect.y + 5,
        baseRect.h - 10,
        baseRect.h - 10
    };

    bool cityBool {};
    mouseAction(cityIcon, cityBool, time, e);
    if (cityBool) BUILDING::uiBuildingIndex = 7;
    SDL_RenderCopy(rend, BUILDING::CITY::cityTex, nullptr, &cityIcon);
}
