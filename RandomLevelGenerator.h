#pragma once

#include "LevelData.h"
#include "game_mode.h"

class RandomLevelGenerator {
private:
    bool isFactoryCell(int x, int y) const;
    bool canUseCell(const LevelData& data, int x, int y) const;
    StatusType randomStatus() const;

public:
    LevelData createLevel(int levelNumber) const;
    GameMode getMode() const;
};
