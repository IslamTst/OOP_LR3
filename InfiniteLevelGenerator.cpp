#include "InfiniteLevelGenerator.h"

LevelData InfiniteLevelGenerator::createLevel(int levelNumber) const {
    return randomGenerator.createLevel(levelNumber);
}

GameMode InfiniteLevelGenerator::getMode() const {
    return GameMode::Infinite;
}
