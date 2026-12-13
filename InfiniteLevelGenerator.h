#pragma once

#include "RandomLevelGenerator.h"

class InfiniteLevelGenerator {
private:
    RandomLevelGenerator randomGenerator;

public:
    LevelData createLevel(int levelNumber) const;
    GameMode getMode() const;
};
