#include "LevelData.h"
#include "constants.h"
#include <stdexcept>

LevelData::LevelData()
    : width(0),
      height(0),
      playerX(0),
      playerY(0),
      factoryX(0),
      factoryY(0),
      factorySpawnInterval(GameConstants::FACTORY_SPAWN_INTERVAL),
      valid(false)
{
}

LevelData::LevelData(int widthValue, int heightValue)
    : width(widthValue),
      height(heightValue),
      playerX(0),
      playerY(0),
      factoryX(0),
      factoryY(0),
      factorySpawnInterval(GameConstants::FACTORY_SPAWN_INTERVAL),
      valid(widthValue >= GameConstants::MIN_FIELD_SIZE &&
            widthValue <= GameConstants::MAX_FIELD_SIZE &&
            heightValue >= GameConstants::MIN_FIELD_SIZE &&
            heightValue <= GameConstants::MAX_FIELD_SIZE)
{
    if (!valid) {
        return;
    }

    CellData cell;
    cell.passable = true;
    cell.movementCost = GameConstants::DEFAULT_CELL_MOVEMENT_COST;
    cells.assign(width * height, cell);
}

int LevelData::index(int x, int y) const {
    if (x < 0 || x >= width || y < 0 || y >= height) {
        throw std::out_of_range("Level cell is outside the field");
    }
    return y * width + x;
}

bool LevelData::isValid() const {
    return valid;
}

void LevelData::setValid(bool value) {
    valid = value;
}

int LevelData::getWidth() const {
    return width;
}

int LevelData::getHeight() const {
    return height;
}

void LevelData::setPlayerStart(int x, int y) {
    playerX = x;
    playerY = y;
}

int LevelData::getPlayerX() const {
    return playerX;
}

int LevelData::getPlayerY() const {
    return playerY;
}

void LevelData::setFactory(int x, int y, int spawnInterval) {
    factoryX = x;
    factoryY = y;
    factorySpawnInterval = spawnInterval;
}

int LevelData::getFactoryX() const {
    return factoryX;
}

int LevelData::getFactoryY() const {
    return factoryY;
}

int LevelData::getFactorySpawnInterval() const {
    return factorySpawnInterval;
}

LevelData::CellData& LevelData::getCell(int x, int y) {
    return cells[index(x, y)];
}

const LevelData::CellData& LevelData::getCell(int x, int y) const {
    return cells[index(x, y)];
}

void LevelData::addEnemy(int x, int y, int rank) {
    enemies.push_back({x, y, rank});
}

const std::vector<LevelData::EnemyData>& LevelData::getEnemies() const {
    return enemies;
}
