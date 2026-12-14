#include "RandomLevelGenerator.h"
#include "constants.h"
#include <algorithm>
#include <cstdlib>

bool RandomLevelGenerator::isFactoryCell(int x, int y) const {
    return x >= GameConstants::FACTORY_X &&
           x < GameConstants::FACTORY_X + GameConstants::FACTORY_SIZE &&
           y >= GameConstants::FACTORY_Y &&
           y < GameConstants::FACTORY_Y + GameConstants::FACTORY_SIZE;
}

bool RandomLevelGenerator::canUseCell(const LevelData& data, int x, int y) const {
    if (x < 0 || x >= data.getWidth() || y < 0 || y >= data.getHeight()) {
        return false;
    }
    if (x == GameConstants::PLAYER_START_X && y == GameConstants::PLAYER_START_Y) {
        return false;
    }
    if (isFactoryCell(x, y)) {
        return false;
    }
    return data.getCell(x, y).passable;
}

StatusType RandomLevelGenerator::randomStatus() const {
    return static_cast<StatusType>(std::rand() % GameConstants::STATUS_TYPE_COUNT);
}

LevelData RandomLevelGenerator::createLevel(int levelNumber) const {
    if (levelNumber < 1) {
        return LevelData();
    }

    LevelData data(GameConstants::FIELD_WIDTH, GameConstants::FIELD_HEIGHT);
    data.setPlayerStart(GameConstants::PLAYER_START_X, GameConstants::PLAYER_START_Y);
    data.setFactory(
        GameConstants::FACTORY_X,
        GameConstants::FACTORY_Y,
        std::max(GameConstants::MIN_SPAWN_INTERVAL,
                 GameConstants::FACTORY_SPAWN_INTERVAL - (levelNumber - 1) / 2)
    );

    int wallCount = std::min(3 + levelNumber, 10);
    int wallsPlaced = 0;
    int attempts = 0;
    while (wallsPlaced < wallCount && attempts < 300) {
        ++attempts;
        int x = std::rand() % data.getWidth();
        int y = std::rand() % data.getHeight();

        if (!canUseCell(data, x, y)) {
            continue;
        }
        data.getCell(x, y).passable = false;
        ++wallsPlaced;
    }

    int terrainCount = std::min(1 + levelNumber / 2, 5);
    int terrainPlaced = 0;
    attempts = 0;
    while (terrainPlaced < terrainCount && attempts < 200) {
        ++attempts;
        int x = std::rand() % data.getWidth();
        int y = std::rand() % data.getHeight();
        if (!canUseCell(data, x, y)) {
            continue;
        }
        data.getCell(x, y).movementCost = GameConstants::SLOW_CELL_MOVEMENT_COST;
        ++terrainPlaced;
    }

    int desiredStatusCells = std::min(2 + levelNumber * 2, 30);
    int statusCellsPlaced = 0;
    attempts = 0;
    while (statusCellsPlaced < desiredStatusCells && attempts < 1200) {
        ++attempts;
        int x = std::rand() % data.getWidth();
        int y = std::rand() % data.getHeight();
        if (!canUseCell(data, x, y) || !data.getCell(x, y).statuses.empty()) {
            continue;
        }

        LevelData::CellData& cell = data.getCell(x, y);
        cell.statuses.push_back(randomStatus());

        int secondStatusChance = std::min(10 + levelNumber * 5, 60);
        if (levelNumber >= 3 && std::rand() % 100 < secondStatusChance) {
            cell.statuses.push_back(randomStatus());
        }
        ++statusCellsPlaced;
    }

    int enemyCount = std::min(1 + (levelNumber - 1) / 2, 4);
    int enemiesPlaced = 0;
    attempts = 0;
    while (enemiesPlaced < enemyCount && attempts < 400) {
        ++attempts;
        int x = std::rand() % data.getWidth();
        int y = std::rand() % data.getHeight();
        if (!canUseCell(data, x, y)) {
            continue;
        }

        bool occupiedByEnemy = false;
        for (const LevelData::EnemyData& enemy : data.getEnemies()) {
            if (enemy.x == x && enemy.y == y) {
                occupiedByEnemy = true;
                break;
            }
        }
        if (occupiedByEnemy) {
            continue;
        }

        data.addEnemy(x, y, levelNumber);
        ++enemiesPlaced;
    }

    if (enemiesPlaced == 0) {
        return LevelData();
    }

    return data;
}

GameMode RandomLevelGenerator::getMode() const {
    return GameMode::Random;
}
