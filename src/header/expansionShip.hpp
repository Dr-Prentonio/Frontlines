//
// Created by Tobias on 27.12.26.
//

#ifndef STRATEGIE_GAME_EXPANSIONSHIP_HPP
#define STRATEGIE_GAME_EXPANSIONSHIP_HPP

#include <array>
#include <vector>
#include <glm/vec2.hpp>
#include <SDL2/SDL.h>

namespace EXPANSION_SHIP {
    // enum class to access sRect array safe and easy
    enum class Direction {
        North,
        NorthEast,
        East,
        SouthEast,
        South,
        SouthWest,
        West,
        NorthWest,
    };

    // this holds the information of the position of each rotation of the sprite
    // has to be called using enum "Direction" or helper func "getSourceRect(...)":
    // sRect[static_cast<int>(Direction::*Direction*)];
    constexpr std::array<SDL_Rect, 8> sRect {
        {
            {.x = 0, .y = 0, .w = 102, .h = 102},   // top
            {.x = 102, .y = 0, .w = 102, .h = 102}, // top right
            {.x = 204, .y = 0, .w = 102, .h = 102}, // right
            {.x = 306, .y = 0, .w = 102, .h = 102}, // down right
            {.x = 408, .y = 0, .w = 102, .h = 102}, // down
            {.x = 510, .y = 0, .w = 102, .h = 102}, // down left
            {.x = 612, .y = 0, .w = 102, .h = 102}, // left
            {.x = 714, .y = 0, .w = 102, .h = 102}, // top left
        }
    };

    // to translate the Direction into floating point numbers for easier calculation
    constexpr std::array rotationDegree {
        0.0f,   // north
        45.0f,  // north-east
        90.0f,  // east
        135.0f, // south-east
        180.0f, // south
        225.0f, // south-west
        270.0f, // west
        315.0f  // north-west
    };

    // helper function to access the source rect for the sprite a tiny tiny bit easier
    // direction => Direction::...
    // output => source Rect for this
    inline SDL_Rect getSourceRect(const Direction& direction) {
        return sRect[static_cast<int>(direction)];
    }

    // helper function that returns the rotation in degree for the facing Direction
    inline float getRotation(const Direction& direction) {
        return rotationDegree[static_cast<int>(direction)];
    }

    // sprite of the ship
    inline SDL_Texture* shipSprite {};
    constexpr glm::ivec2 textureSize {102, 102}; // size of each slice of the sprite
    constexpr int movementSpeed {15}; // movement speed of the ship
    constexpr int rayLength {12}; // length of the raycasts in tiles

    struct Raycast {
        Direction facingDirection {}; // in what direction the raycast is facing (rotation)
        glm::ivec2 targetPos {}; // the x, y cords where the ray ends
        bool hasHit {false}; // if the raycast hit anything other than water
    };

    // the actual ship itself
    struct ExpansionShip {
        Direction rotation {};                  // rotation of the sprite
        glm::ivec2 currentPos {};               // position of the Ship in the world
        glm::ivec2 targetPos {};                // where the ship wants to travel to
        glm::ivec2 moveVector {};               // vector (Target - Spawn)
        glm::ivec2 dodgeVector {};              // alt vector
        std::array<Raycast, 8> raycast {};
    };

    inline std::vector<ExpansionShip> ships {};

    int init();
    void spawn();
    void update(); // gets called every frame
}

#endif //STRATEGIE_GAME_EXPANSIONSHIP_HPP
