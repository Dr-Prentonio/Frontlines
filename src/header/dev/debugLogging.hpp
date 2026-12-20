//
// Created by tobias on 23.10.26
//

#ifndef STRATEGIE_GAME_DEBUGLOGGING_HPP
#define STRATEGIE_GAME_DEBUGLOGGING_HPP

#define RESET   "\033[0m"
#define RED     "\033[1;31m"
#define YELLOW  "\033[1;33m"
#define GREEN   "\033[1;32m"
#define BLUE    "\033[1;34m"
#define PINK    "\033[1;35m"
#define CYAN    "\033[1;36m"

#include <iostream>
#include <chrono>
#include <format>
#include <source_location>
#include <fstream>
#include <filesystem>

namespace ch = std::chrono;

#include "glm/glm.hpp"

// Loging & Debugging
namespace LOG {

    // template for the loggers
    inline void messageBuilder(
        const std::string& color,
        const std::string& prefix,
        const std::string &msg,
        const std::source_location loc = std::source_location::current()) {

        auto time = ch::floor<ch::milliseconds>(ch::system_clock::now());

        const std::string rawFunc = loc.function_name();
        const size_t bracketPos = rawFunc.find('(');
        const std::string ploh = (bracketPos != std::string::npos) ? rawFunc.substr(0, bracketPos) : rawFunc;

        // cout templace
        std::cout   << color
                    << "[ " << prefix << " | "
                    << std::format("{:%T}", time)
                    << " | Func: " << ploh << "()"
                    << " | Line: " << loc.line()
                    << " ] : "
                    << RESET
                    << msg
                    << "\n";
    }

    // Informative
    inline void INFO(std::string msg, const std::source_location& loc = std::source_location::current()) {
        messageBuilder(GREEN, "INFO ", msg, loc);
    }
    inline void DEBUG(const std::string& msg, const std::source_location& loc = std::source_location::current()) {
        messageBuilder(BLUE, "DEBUG ", msg, loc);
    }
    inline void INIT_SUCCESS(const std::string& msg, const std::source_location& loc = std::source_location::current()) {
        messageBuilder(CYAN, "INIT SUCCESS 󰇚", msg, loc);
    }

    // Warning
    inline void WARN(const std::string& msg, const std::source_location& loc = std::source_location::current()) {
        messageBuilder(YELLOW, "WARNING ", msg, loc);
    }
    inline void ERR(const std::string& msg, const std::source_location& loc = std::source_location::current()) {
        messageBuilder(RED, "ERROR ", msg, loc);
    }
    inline void INIT_ERR(const std::string& msg, const std::source_location& loc = std::source_location::current()) {
        messageBuilder(PINK, "INIT ERROR 󱂰", msg, loc);
    }

    enum class LogType {
        INFO,
        WARN,
        ERR,
        INIT_SUCCESS,
        INIT_ERROR,
        DEBUG
    };

    inline std::string_view logTypeFeedback(const LogType type) {
        switch (type) {
            case LogType::INFO:
                return " INFO | ";
            case LogType::WARN:
                return " WARN | ";
            case LogType::ERR:
                return " ERR | ";
            case LogType::INIT_SUCCESS:
                return " INIT_SUCCESS | ";
            case LogType::INIT_ERROR:
                return " INIT_ERROR | ";
            case LogType::DEBUG:
                return " DEBUG | ";
            default: break;
        }

        return "UNKNOWN TYPE";
    }

    inline void LOG_DUMPER(const std::string& msg, const LogType type, const std::source_location& loc = std::source_location::current()) {

        // vars
        static std::ofstream logFile;
        const auto time = ch::floor<ch::milliseconds>(ch::system_clock::now());

        // first time init
        static bool firstRun = false;
        if (!firstRun) {
            namespace fs = std::filesystem;

            const fs::path dir {"logs"};

            if (!fs::exists(dir)) {
                ERR("Directory 'logs' not found, creating now");
                fs::create_directory(dir);
            }

            if (!fs::is_directory(dir)) {
                ERR("'Logs' isnt a directory, stoping (dont wanna overwrite files)");
                return;
            }

            int fileCount {0};
            fs::path latestFile {};
            fs::file_time_type latestTime {};

            for (const auto& plok : fs::directory_iterator(dir)) {
                if (plok.is_regular_file()) {
                    fileCount++;

                    fs::file_time_type currentTime = plok.last_write_time();

                    if (fileCount == 1 or currentTime > latestTime) {
                        latestTime = currentTime;
                        latestFile = plok.path();
                    }
                }
            }

            if (fileCount >= 20) {
                WARN("Too many log files (over 20), removing latest");

                try {
                    fs::remove(latestFile);
                } catch (const fs::filesystem_error& e) {
                    ERR("Couldnt remove log file " + std::string(e.what()));
                }
            }

            const auto timeStamp = ch::floor<ch::seconds>(ch::system_clock::now());
            const std::string path =
                "logs/log-" + std::format("{:%Y_%m_%d-%H_%M_%S}", timeStamp) + ".log";

            logFile.open(path, std::ios::app);

            firstRun = true;
        }

        const std::string rawFunc = loc.function_name();
        const size_t bracketPos = rawFunc.find('(');
        const std::string alternated =
            (bracketPos != std::string::npos) ? rawFunc.substr(0, bracketPos) : rawFunc;

        if (logFile.is_open()) {

            logFile << "[ "
            << logTypeFeedback(type)
            << std::format("{:%T}", time)
            << " | Func: " << alternated << "()"
            << " | Line: " << loc.line()
            << " ] : "
            << msg
            << "\n";
        }
    }

}



#endif //STRATEGIE_GAME_DEBUGLOGGING_HPP
