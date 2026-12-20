//
// Created by tobias on 23.10.26.
//

#include "../header/dev/debugLogging.hpp"
#include "../header/dev/devModeClasses.hpp"

void DEV_MODE::UI::drawCheckBox(const CheckBoxClass& checkBox) {
    SDL_Renderer* rend {WINDOW::rend};

    // render text as an tex
    SDL_Surface* tempSur = TTF_RenderUTF8_Blended(
        TEXT::labelFont,
        checkBox.description.c_str(),
        (SDL_Color){85,85,85,255}
        );

    SDL_Texture* tempTex = SDL_CreateTextureFromSurface(rend, tempSur);

    const int width {tempSur->w};
    const int height {tempSur->h};

    SDL_FreeSurface(tempSur);

    SDL_SetRenderDrawColor(rend, 25, 25, 25, 255);

    for (int b {0}; b < 2; b++) {

        constexpr int padding { 7 };

        SDL_Rect temp {
            .x = checkBox.drect.x - padding + b,
            .y = checkBox.drect.y - padding + b,
            .w = padding * 4 + checkBox.drect.w + width - b * 2,
            .h = padding * 2 + checkBox.drect.h - b * 2
        };

        SDL_RenderDrawRect(rend, &temp);
    }

    const SDL_Rect texRect {
        .x = checkBox.drect.w + checkBox.drect.x + 10,
        .y = checkBox.drect.y - 2,
        .w = width,
        .h = height
    };

    SDL_RenderCopy(rend, tempTex, nullptr, &texRect);

    SDL_SetRenderDrawColor(rend, 155, 155, 155, 255);

    for (int i {0}; i < 3; i++) {
        SDL_Rect rect = {
            checkBox.drect.x + i,
            checkBox.drect.y + i,
            checkBox.drect.w - (i * 2),
            checkBox.drect.h - (i * 2),
        };

        SDL_RenderDrawRect(rend, &rect);
    }

    if (checkBox.checked) {
        SDL_SetRenderDrawColor(rend, 150, 0, 0 ,255);

        constexpr int thickness = 3;

        for (int i = 0; i < thickness;  i++) {

            SDL_RenderDrawLine(rend,
                checkBox.drect.x + i,
                checkBox.drect.y,
                checkBox.drect.w + i + checkBox.drect.x - thickness,
                checkBox.drect.h + checkBox.drect.y);

            SDL_RenderDrawLine(rend,
                checkBox.drect.x + i,
                checkBox.drect.y + checkBox.drect.h,
                checkBox.drect.w + i + checkBox.drect.x - thickness,
                checkBox.drect.y);
        }
    }
}

void DEV_MODE::UI::initCheckBox(const SDL_Rect& drect, const std::string& description, const bool preChecked) {
    CheckBoxClass checkBox;

    checkBox.drect = drect;
    checkBox.checked = preChecked;
    checkBox.description = description;

    checkBoxes.push_back(checkBox);
}

void DEV_MODE::UI::TEXT::initLabel(const SDL_Rect& drect, const std::string& text, const int textScale) {
    SDL_Renderer* rend = WINDOW::rend;

    // set font temp to wanted size
    TTF_SetFontSize(labelFont, textScale);

    // render text as an tex
    SDL_Surface* tempSur = TTF_RenderUTF8_Blended_Wrapped(
        labelFont,
        text.c_str(),
        (SDL_Color){85,85,85,255},
        0
        );

    // set back to original size
    TTF_SetFontSize(labelFont, 24);

    SDL_Texture* tempTex = SDL_CreateTextureFromSurface(rend, tempSur);

    const int width {tempSur->w};
    const int height {tempSur->h};

    LabelClass label;

    // update label
    label.drect = {
        drect.x,
        drect.y,
        drect.w + width,
        drect.h + height
    };

    label.texture = tempTex;

    labels.push_back(label);

    // free memory
    SDL_FreeSurface(tempSur);
}
