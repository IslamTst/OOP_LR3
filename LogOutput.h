#pragma once
#include <string>
#include "log_level.h"

class SingleFileOutput {
    std::string fileName;
public:
    explicit SingleFileOutput(const std::string& path = "game.log");
    bool write(LogLevel level, const std::string& message) const;
};

class SplitFileOutput {
    std::string infoFile;
    std::string errorFile;
public:
    SplitFileOutput(const std::string& info = "info.log",
                    const std::string& errors = "errors.log");
    bool write(LogLevel level, const std::string& message) const;
};
