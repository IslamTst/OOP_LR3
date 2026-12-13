#pragma once

#include <string>
#include <istream>
#include "LevelData.h"
#include "game_mode.h"

class FixedLevelGenerator {
private:
    std::string fileName;
    bool readOneLevel(std::istream& input, int& levelIndex, LevelData& result) const;

public:
    explicit FixedLevelGenerator(const std::string& path = "levels.txt");

    LevelData createLevel(int levelNumber) const;
    GameMode getMode() const;
};
