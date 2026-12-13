#include "FixedLevelGenerator.h"
#include "constants.h"
#include <fstream>

FixedLevelGenerator::FixedLevelGenerator(const std::string& path)
    : fileName(path)
{
}

bool FixedLevelGenerator::readOneLevel(
    std::istream& input,
    int& levelIndex,
    LevelData& result
) const {
    std::string label;
    if (!(input >> label) || label != "LEVEL") {
        return false;
    }
    if (!(input >> levelIndex)) {
        return false;
    }



    int width = 0;
    int height = 0;
    if (!(input >> label >> width >> height) || label != "SIZE") {
        return false;
    }

    LevelData data(width, height);
    if (!data.isValid()) {
        return false;
    }


    int playerX = 0;
    int playerY = 0;
    if (!(input >> label >> playerX >> playerY) || label != "PLAYER") {
        return false;
    }
    if (playerX < 0 || playerX >= width || playerY < 0 || playerY >= height) {
        return false;
    }
    data.setPlayerStart(playerX, playerY);



    int factoryX = 0;
    int factoryY = 0;
    int spawnInterval = 0;
    if (!(input >> label >> factoryX >> factoryY >> spawnInterval) || label != "FACTORY") {
        return false;
    }
    data.setFactory(factoryX, factoryY, spawnInterval);

    int enemyCount = 0;
    if (!(input >> label >> enemyCount) || label != "ENEMIES" || enemyCount < 0) {
        return false;
    }

    for (int i = 0; i < enemyCount; ++i) {
        int x = 0;
        int y = 0;
        int rank = 0;
        if (!(input >> x >> y >> rank)) {
            return false;
        }
        if (x < 0 || x >= width || y < 0 || y >= height || rank < 1) {
            return false;
        }
        data.addEnemy(x, y, rank);
    }


    int wallCount = 0;
    if (!(input >> label >> wallCount) || label != "WALLS" || wallCount < 0) {
        return false;
    }
    for (int i = 0; i < wallCount; ++i) {
        int x = 0;
        int y = 0;
        if (!(input >> x >> y)) {
            return false;
        }
        if (x < 0 || x >= width || y < 0 || y >= height) {
            return false;
        }
        data.getCell(x, y).passable = false;
    }


    int terrainCount = 0;
    if (!(input >> label >> terrainCount) || label != "TERRAIN" || terrainCount < 0) {
        return false;
    }
    for (int i = 0; i < terrainCount; ++i) {
        int x = 0;
        int y = 0;
        int movementCost = 0;
        if (!(input >> x >> y >> movementCost)) {
            return false;
        }
        if (x < 0 || x >= width || y < 0 || y >= height ||
            movementCost < GameConstants::DEFAULT_CELL_MOVEMENT_COST) {
            return false;
        }
        data.getCell(x, y).movementCost = movementCost;
    }

    int statusCount = 0;
    if (!(input >> label >> statusCount) || label != "STATUSES" || statusCount < 0) {
        return false;
    }
    for (int i = 0; i < statusCount; ++i) {
        int x = 0;
        int y = 0;
        int type = 0;
        if (!(input >> x >> y >> type)) {
            return false;
        }
        if (x < 0 || x >= width || y < 0 || y >= height || type < 0 || type >= 7) {
            return false;
        }
        LevelData::CellData& cell = data.getCell(x, y);
        if (static_cast<int>(cell.statuses.size()) >= 2) {
            return false;
        }
        cell.statuses.push_back(static_cast<StatusType>(type));
    }

    if (!(input >> label) || label != "END") {
        return false;
    }

    result = data;
    return true;
}

LevelData FixedLevelGenerator::createLevel(int levelNumber) const {
    std::ifstream input(fileName);
    if (!input || levelNumber < 1) {
        return LevelData();
    }

    std::string label;
    int levelCount = 0;
    if (!(input >> label >> levelCount) || label != "LEVELS" || levelCount < levelNumber) {
        return LevelData();
    }

    for (int i = 0; i < levelCount; ++i) {
        LevelData result;
        int levelIndex = 0;
        if (!readOneLevel(input, levelIndex, result)) {
            return LevelData();
        }
        if (levelIndex == levelNumber) {
            return result;
        }
    }

    return LevelData();
}



GameMode FixedLevelGenerator::getMode() const {
    return GameMode::Fixed;
}
