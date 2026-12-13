#pragma once

#include <array>
#include <fstream>
#include <string>
#include "log_level.h"

template<bool SeparateFiles>
class Logger {
private:
    std::array<bool, 4> enabled;
    std::string allLogFile;
    std::string infoLogFile;
    std::string errorLogFile;

    const char* levelName(LogLevel level) const {
        if (level == LogLevel::ProgramInfo) {
            return "PROGRAM_INFO";
        }
        if (level == LogLevel::GameInfo) {
            return "GAME_INFO";
        }
        if (level == LogLevel::ProgramError) {
            return "PROGRAM_ERROR";
        }
        return "GAME_ERROR";
    }

    bool isError(LogLevel level) const {
        return level == LogLevel::ProgramError || level == LogLevel::GameError;
    }

    void clearFiles() const {
        if constexpr (SeparateFiles) {
            std::ofstream info(infoLogFile, std::ios::trunc);
            std::ofstream errors(errorLogFile, std::ios::trunc);
        }
        else {
            std::ofstream all(allLogFile, std::ios::trunc);
        }
    }

public:
    Logger(
        bool programInfo,
        bool gameInfo,
        bool programError,
        bool gameError,
        const std::string& allFile = "game.log",
        const std::string& infoFile = "info.log",
        const std::string& errorFile = "errors.log"
    )
        : enabled{programInfo, gameInfo, programError, gameError},
          allLogFile(allFile),
          infoLogFile(infoFile),
          errorLogFile(errorFile)
    {
        clearFiles();
    }

    bool isEnabled(LogLevel level) const {
        return enabled[static_cast<int>(level)];
    }

    void setEnabled(LogLevel level, bool value) {
        enabled[static_cast<int>(level)] = value;
    }

    bool log(LogLevel level, const std::string& message) const {
        if (!isEnabled(level)) {
            return true;
        }

        std::string fileName = allLogFile;
        if constexpr (SeparateFiles) {
            fileName = isError(level) ? errorLogFile : infoLogFile;
        }

        std::ofstream output(fileName, std::ios::app);
        if (!output) {
            return false;
        }

        output << '[' << levelName(level) << "] " << message << '\n';
        return static_cast<bool>(output);
    }
};
