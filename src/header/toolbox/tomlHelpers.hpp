//
// Created by Tobias on 14.12.26.
//

#ifndef STRATEGIE_GAME_TOMLHELPERS_HPP
#define STRATEGIE_GAME_TOMLHELPERS_HPP

#include <toml++/toml.hpp>
#include <glm/glm.hpp>

namespace TOOLBOX::TOML::GENERAL {

    // returns 0 if succeeded, -1 if failed
    int openFile(
        const std::string_view& path,
        toml::table& file
        );

}

namespace TOOLBOX::TOML::READ {

    // table: toml file to use
    // key: the line to search eg: desert.shape = 3
    // fallback: if reading fails it will auto toggle to this
    // debug: decides if it gives back error a message or not BUT it replaces fallback with -1
    int int32(
        const toml::table& table,
        std::string_view key,
        int fallback = 0,
        bool debug = true
        );

    // table: toml file to use
    // key: the line to search eg: desert.shape = 3
    // fallback: if reading fails it will auto toggle to this
    // debug: decides if it gives back error a message or not BUT it replaces fallback with -1
    float float32(
        const toml::table& table,
        std::string_view key,
        float fallback = 0,
        bool debug = true
        );

    // table: toml file to use
    // key: the line to search eg: desert.shape = 3
    // fallback: if reading fails it will auto toggle to this
    // debug: decides if it gives back error a message or not BUT it replaces fallback with -1
    glm::ivec2 ivec2(
        const toml::table& table,
        std::string_view key,
        glm::ivec2 fallback = {0, 0},
        bool debug = true
        );

    // table: toml file to use
    // key: the line to search eg: desert.shape = 3
    // fallback: if reading fails it will auto toggle to this
    // debug: decides if it gives back error a message or not BUT it replaces fallback with -1
    glm::vec2 vec2(
        const toml::table& table,
        std::string_view key,
        glm::vec2 fallback = {0, 0},
        bool debug = true
        );

    // table: toml file to use
    // key: the line to search eg: desert.shape = 3
    // fallback: if reading fails it will auto toggle to this
    // debug: decides if it gives back error a message or not BUT it replaces fallback with -1
    std::string string(
        const toml::table& table,
        std::string_view key,
        std::string fallback = "",
        bool debug = true
        );
}

#endif //STRATEGIE_GAME_TOMLHELPERS_HPP