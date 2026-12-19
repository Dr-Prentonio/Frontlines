//
// Created by Tobias on 14.12.26.
//

#ifndef STRATEGIE_GAME_TOMLHELPERS_HPP
#define STRATEGIE_GAME_TOMLHELPERS_HPP

#include <toml++/toml.hpp>
#include <glm/glm.hpp>

namespace TOOLBOX::TOML::GENERAL {

    // returns 0 if succeeded, -1 if failed
    inline int openFile(
        const std::string_view& path,
        toml::table& file
        ) {

        try {
            file = toml::parse_file(path);
        }
        catch (std::exception& e) {
            LOG::ERR(e.what() + std::string(": ") + std::string(path));
            return -1;
        }

        return 0;
    }

}

namespace TOOLBOX::TOML::READ {

    // table: toml file to use
    // key: the line to search eg: desert.shape = 3
    // fallback: if reading fails it will auto toggle to this
    // debug: decides if it gives back error a message or not BUT it replaces fallback with -1
    inline int int32(
        const toml::table& table,
        const std::string_view key,
        int fallback = 0,
        const bool debug = false
        ) {

            std::string debugString {};

            if (debug) {
                fallback = -1;
                debugString = "<<< DEBUG MODE >>> ";
            }

            const auto value = table.at_path(key).value_or(fallback);

            LOG::LOG_DUMPER(debugString + "Reading int " + std::string(key) + " with value " + std::to_string(value), LOG::LogType::INFO);

            if (debug and value == fallback) {
                LOG::WARN("Failed reading config " + std::string(key));
            }

            return value;
    }

    // table: toml file to use
    // key: the line to search eg: desert.shape = 3
    // fallback: if reading fails it will auto toggle to this
    // debug: decides if it gives back error a message or not BUT it replaces fallback with -1
    inline float float32(
        const toml::table& table,
        const std::string_view key,
        float fallback = 0,
        const bool debug = false
        ) {

        std::string debugString {};

        if (debug) {
            fallback = -1;
            debugString = "<<< DEBUG MODE >>> ";
        }

        const auto value = table.at_path(key).value_or(fallback);

        LOG::LOG_DUMPER(debugString + "Reading float " + std::string(key) + " with value " + std::to_string(value), LOG::LogType::INFO);

        if (debug and value == fallback) {
            LOG::WARN("Failed reading config " + std::string(key));
        }

        return value;
    }

    // table: toml file to use
    // key: the line to search eg: desert.shape = 3
    // fallback: if reading fails it will auto toggle to this
    // debug: decides if it gives back error a message or not BUT it replaces fallback with -1
    inline glm::ivec2 ivec2(
        const toml::table& table,
        const std::string_view key,
        glm::ivec2 fallback = {0, 0},
        const bool debug = false
        ) {

        const auto* array = table.at_path(key).as_array();
        if (!array) return fallback;

        std::string debugString {};

        if (debug) {
            fallback = {-1, -1};
            debugString = "<<< DEBUG MODE >>> ";
        }

        const glm::ivec2 value {
            array->at(0).value_or(fallback.x),
            array->at(1).value_or(fallback.y)
        };

        LOG::LOG_DUMPER(debugString + "Reading int array " + std::string(key) + " with value " + std::to_string(value.x) + " x " + std::to_string(value.y), LOG::LogType::INFO);

        if (debug and value == fallback) {
            LOG::WARN("Failed reading config " + std::string(key));
        }

        return value;
    }

    // table: toml file to use
    // key: the line to search eg: desert.shape = 3
    // fallback: if reading fails it will auto toggle to this
    // debug: decides if it gives back error a message or not BUT it replaces fallback with -1
    inline glm::vec2 vec2(
        const toml::table& table,
        const std::string_view key,
        glm::vec2 fallback = {0, 0},
        const bool debug = false
        ) {
        const auto* array = table.at_path(key).as_array();
        if (!array) return fallback;

        std::string debugString {};

        if (debug) {
            fallback = {-1, -1};
            debugString = "<<< DEBUG MODE >>> ";
        }

        const glm::vec2 value {
            array->at(0).value_or(fallback.x),
            array->at(1).value_or(fallback.y)
        };

        LOG::LOG_DUMPER(debugString + "Reading float array " + std::string(key) + " with value " + std::to_string(value.x) + " x " + std::to_string(value.y), LOG::LogType::INFO);

        if (debug and value == fallback) {
            LOG::WARN("Failed reading config " + std::string(key));
        }

        return value;
    }

    // table: toml file to use
    // key: the line to search eg: desert.shape = 3
    // fallback: if reading fails it will auto toggle to this
    // debug: decides if it gives back error a message or not BUT it replaces fallback with -1
    inline std::string string(
        const toml::table& table,
        const std::string_view key,
        std::string fallback = "",
        const bool debug = false
        ) {

        std::string debugString {};

        if (debug) {
            fallback = "XXX-XXX";
            debugString = "<<< DEBUG MODE >>> ";
        }

        const std::string value {table.at_path(key).value_or(fallback)};

        LOG::LOG_DUMPER(debugString + "Reading string " + std::string(key) + " with value " + value, LOG::LogType::INFO);

        if (debug and value == fallback) {
            LOG::WARN("Failed reading config " + std::string(key));
        }

        return value;
    }
}

#endif //STRATEGIE_GAME_TOMLHELPERS_HPP