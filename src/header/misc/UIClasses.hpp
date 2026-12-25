//
// Created by tobias on 13.10.26.
//

#ifndef STRATEGIE_GAME_UICLASSES_HPP
#define STRATEGIE_GAME_UICLASSES_HPP

// SDL2 Includes
#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>

#include <iostream>

#include "glm/glm.hpp"

// TODO: Cleanup this namespace
namespace UI {

    namespace COLORS {
        constexpr SDL_Color baseColor   {55, 55, 55, 220};
        constexpr SDL_Color borderColor {100, 100, 100, 220};

        constexpr SDL_Color mouseHover  {70, 70, 70, 220};
        constexpr SDL_Color mouseClick  {80, 80, 80, 220};

        constexpr SDL_Color textColor   {220, 220, 220, 220};
    }

    namespace FONTS {
        inline TTF_Font* terminessNormal   {};
        inline TTF_Font* terminessBold     {};
        inline TTF_Font* robotoMonoBold    {};
    }

    // general ui manager
    void UIManager(SDL_Renderer* rend, SDL_Event &e);

    // overview for the resources
    namespace RESOURCE_OVERVIEW {
        void draw();
    }

    // minimap
    namespace MINIMAP {
        inline SDL_Texture* minimap {};
        inline glm::ivec2 texSize {};

        // position is not used by the minimap but by other ui elements for allignment
        inline SDL_Rect position {};

        // generate the minimap
        void draw();
    }

    // tooltip
    // TODO: improve tooltip to also include ui information and add a timer that after 3 sec the tooltip automaticly shows up
    namespace TOOLTIP {
        inline bool enable {};
        inline std::string text {};
        inline std::string title {};

        // surface mode shows information about specialized fields ig
        void surfaceMode(SDL_Renderer* rend);
        void manager();
    }

    // debug overview to view some data
    // TODO: improve debug view
    namespace DEBUG {
        inline bool enable {};

        inline SDL_Texture* debugText;

        void getInfo();
        void draw();
    }

    // for tools
    namespace TOOL {
        void mouseAction(
            const SDL_Rect& collisionRect,   // rect of the ui element
            bool& clickState,                // state of the boolean
            Uint32& timer,                   // timeout for design
            SDL_Event& e);                   // event for mouseclick

        // selection of which tool to use
        namespace SELECT {
            enum class ToolIndex {
                war,
                build,
                mine
            };
            struct Textures_Def {
                SDL_Texture* build  {};
                SDL_Texture* war    {};
                SDL_Texture* mine   {};
            };

            // rect of the ui element
            inline SDL_Rect bgRect {};

            inline Textures_Def textures {};

            // default should be war but for debuging it might be build
            inline ToolIndex index {ToolIndex::war};

            int init();
            void drawBar(SDL_Event &e);
        }

        // building menu
        namespace BUILDTOOL {
            struct Textures_Def {
                SDL_Texture* factory {nullptr};
                SDL_Texture* city {nullptr};
            };

            inline Textures_Def textures {};

            inline SDL_Rect baseRect {};

            // subpanels of each category
            namespace SUBPANEL {

                // for factory placement
                inline bool enableFactory {};
                void drawFactorySub(SDL_Event &e);

                // for city placement
                inline bool enableCity {};
                void drawCitySub(SDL_Event &e);
            }

            int init();
            void draw(SDL_Event &e);
        }
    }
}



#endif //STRATEGIE_GAME_UICLASSES_HPP
