#pragma once

#include <vector>
#include "status_type.h"

class LevelData {
public:
    struct CellData {
        bool passable;
        int movementCost;
        std::vector<StatusType> statuses;
    };

    struct EnemyData {
        int x;
        int y;
        int rank;
    };

private:
    int width;
    int height;
    int playerX;
    int playerY;
    int factoryX;
    int factoryY;
    int factorySpawnInterval;
    bool valid;
    std::vector<CellData> cells;
    std::vector<EnemyData> enemies;

    int index(int x, int y) const;

public:
    LevelData();
    LevelData(int widthValue, int heightValue);

    bool isValid() const;
    void setValid(bool value);

    int getWidth() const;
    int getHeight() const;

    void setPlayerStart(int x, int y);
    int getPlayerX() const;
    int getPlayerY() const;

    void setFactory(int x, int y, int spawnInterval);
    int getFactoryX() const;
    int getFactoryY() const;
    int getFactorySpawnInterval() const;

    CellData& getCell(int x, int y);
    const CellData& getCell(int x, int y) const;

    void addEnemy(int x, int y, int rank);
    const std::vector<EnemyData>& getEnemies() const;
};
