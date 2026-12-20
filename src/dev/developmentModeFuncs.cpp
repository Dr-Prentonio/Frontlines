//
// Created by tobias on 23.10.26.
//

#include <thread>

#include "../header/dev/devModeClasses.hpp"
#include "../header/dev/debugLogging.hpp"
#include "../header/misc/generalClasses.hpp"
#include "../header/toolbox/collision.hpp"

// initalize devmode window and so on
int DEV_MODE::init() {

    // window
    WINDOW::win = MAIN::WINDOW::win;

    if (WINDOW::win == nullptr) {
        const std::string err = SDL_GetError();
        LOG::INIT_ERR("Couldnt create dev window: " + err);
        return -1;
    }

    SDL_SetWindowSize(WINDOW::win, 400, 200);
    SDL_SetWindowTitle(WINDOW::win, "Developer Mode");
    SDL_SetWindowSize(WINDOW::win, WINDOW::size.x, WINDOW::size.y);

    LOG::INIT_SUCCESS("Created window");


    // renderer
    WINDOW::rend = MAIN::WINDOW::rend;

    if (WINDOW::rend == nullptr) {
        const std::string err = SDL_GetError();
        LOG::INIT_ERR("Couldnt create renderer: " + err);
        return -1;
    }

    LOG::INIT_SUCCESS("Created renderer");


    // fonts
    if (TTF_Init() != 0) {
        LOG::INIT_ERR("Couldnt init TTF");
        return -1;
    }

    LOG::INIT_SUCCESS("TTF init successfull");

    const std::string font {"assets/Font/FrontlinesFont-Medium.ttf"};
    UI::TEXT::labelFont = TTF_OpenFont(font.c_str(), 24);

    if (UI::TEXT::labelFont == nullptr) {
        LOG::INIT_ERR("Couldnt open font file: " + font + " >> " + TTF_GetError());
        return -1;
    }

    LOG::INIT_SUCCESS("Opened font " + font + " Successfully");



    return 0;
}

void DEV_MODE::draw() {
    SDL_Renderer* rend = WINDOW::rend;

    SDL_SetRenderDrawColor(rend, 0,0,0,255);
    SDL_RenderClear(rend);

    // Draw all checkboxes
    for (const auto& checkBox : UI::checkBoxes) {
        UI::drawCheckBox(checkBox);
    }
    for (const auto& label : UI::TEXT::labels) {
        SDL_RenderCopy(rend, label.texture, nullptr, &label.drect);
    }

    SDL_RenderPresent(rend);
}

void DEV_MODE::input(SDL_Event &e) {

    if (e.type == SDL_MOUSEBUTTONDOWN) {
        if (e.button.button == SDL_BUTTON_LEFT) {

            glm::ivec2 mouse;
            SDL_GetMouseState(&mouse.x, &mouse.y);

            static Uint32 diff = 0;
            static const Uint32 cooldown = 175;

            Uint32 time = SDL_GetTicks();
            if (time - diff >= cooldown) {

                // look which checkbox got clicked
                for (auto& checkBox : UI::checkBoxes) {
                    if (TOOLBOX::COLLISION::checkMouseCollision(mouse, checkBox.drect)) {

                        if (checkBox.checked == false) {
                            checkBox.checked = true;
                        } else {
                            checkBox.checked = false;
                        }
                    }
                }

                diff = time;
            }
        }
    }
}

void DEV_MODE::labelInit() {
    UI::TEXT::initLabel(
        {
            .x = 10,
            .y = WINDOW::size.y - 18 * 3 - 15,
            .w = 0,
            .h = 0
        },
        {
            "< Enter >  to start\n"
              "< Space >  for god-mode\n"
              "< Shift >  for normal game-mode"
        },
        18
        );

    {
        constexpr SDL_Rect rect {
            .x = WINDOW::size.x - 180,
            .y = WINDOW::size.y - 18 * 2 - 10,
            .w = 0,
            .h = 0
        };
        const std::string text {
            "Version: Beta - 0.1.X\n"
            "Made by Prentonio"
        };

        UI::TEXT::initLabel(rect, text, 18);
    }

    {
        constexpr SDL_Rect rect {
            .x = WINDOW::size.x - 260,
            .y = 10,
            .w = 0,
            .h = 0
        };

        const std::string text {
            "FRONTLINES\n"
              "▔▔▔▔▔▔▔▔▔▔"
        };

        UI::TEXT::initLabel(rect, text, 48);
    }
}

int DEV_MODE::loop() {
    SDL_Event event {};

    UI::initCheckBox({.x = 15, .y = 25, .w = 25, .h = 25}, " - God mode", true);
    UI::initCheckBox({.x = 15, .y = 75, .w = 25, .h = 25}, " - Generate test Picture", false);
    UI::initCheckBox({.x = 15, .y = 125, .w = 25, .h = 25}, " - Start in main menu", false);

    labelInit();

    while (true) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                return -1;
            }

            if (event.type == SDL_KEYDOWN) {
                if (event.key.keysym.sym == SDLK_ESCAPE) {
                    return -1;
                }

                if (event.key.keysym.sym == SDLK_LSHIFT) {
                    UI::checkBoxes.at(0).checked = false;
                    return 0;
                }

                // if space is pressed use basic preset
                if (event.key.keysym.sym == SDLK_SPACE) {
                    UI::checkBoxes.at(0).checked = true;
                    return 0;
                }

                if (event.key.keysym.sym == SDLK_RETURN) {
                    return 0;
                }
            }
        }

        input(event);
        draw();

        std::this_thread::sleep_for(std::chrono::milliseconds(16));
    }
}

int DEV_MODE::cleanup() {
    LOG::INFO("Devmode cleanup");

    for (auto& label : UI::TEXT::labels) {
        SDL_DestroyTexture(label.texture);
    }

    TTF_CloseFont(UI::TEXT::labelFont);

    return 0;
}