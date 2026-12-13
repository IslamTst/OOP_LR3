#include "robot_factory.h"
#include "constants.h"

RobotFactory::RobotFactory()
    : x(0), y(0), spawnInterval(GameConstants::FACTORY_SPAWN_INTERVAL), turnsPassed(0)
{
}


RobotFactory::RobotFactory(
    int xValue,
    int yValue,
    int spawnIntervalValue
)
    : x(xValue),
      y(yValue),
      spawnInterval(spawnIntervalValue),
      turnsPassed(0)
{
    if (spawnInterval < GameConstants::MIN_SPAWN_INTERVAL) {
        spawnInterval = GameConstants::MIN_SPAWN_INTERVAL;
    }
}

void RobotFactory::configure(int xValue, int yValue, int spawnIntervalValue) {
    x = xValue;
    y = yValue;
    spawnInterval = spawnIntervalValue;
    if (spawnInterval < GameConstants::MIN_SPAWN_INTERVAL) {
        spawnInterval = GameConstants::MIN_SPAWN_INTERVAL;
    }
    turnsPassed = 0;
}

bool RobotFactory::placeOnField(GameField& field) {
    int lastX = x + GameConstants::FACTORY_SIZE - 1;
    int lastY = y + GameConstants::FACTORY_SIZE - 1;

    if (!field.isInside(x, y) || !field.isInside(lastX, lastY)) {
        return false;
    }

    for (int cellY = y; cellY <= lastY; cellY++) {
        for (int cellX = x; cellX <= lastX; cellX++) {
            if (field.getCell(cellX, cellY).isOccupied()) {
                return false;
            }
        }
    }

    for (int cellY = y; cellY <= lastY; cellY++) {
        for (int cellX = x; cellX <= lastX; cellX++) {
            Cell& cell = field.getCell(cellX, cellY);
            cell.setFactoryPart(true);
            cell.setPassable(false);
        }
    }

    return true;
}

bool RobotFactory::updateTurn() {
    turnsPassed++;

    if (turnsPassed >= spawnInterval) {
        turnsPassed = 0;
        return true;
    }

    return false;
}

bool RobotFactory::findSpawnPosition(
    GameField& field,
    int& spawnX,
    int& spawnY
) const {
    int startX = x - GameConstants::FACTORY_SPAWN_PADDING;
    int startY = y - GameConstants::FACTORY_SPAWN_PADDING;
    int endX = x + GameConstants::FACTORY_SIZE;
    int endY = y + GameConstants::FACTORY_SIZE;

    for (int candidateY = startY; candidateY <= endY; candidateY++) {
        for (int candidateX = startX; candidateX <= endX; candidateX++) {
            bool insideFactory =
                candidateX >= x && candidateX < x + GameConstants::FACTORY_SIZE &&
                candidateY >= y && candidateY < y + GameConstants::FACTORY_SIZE;

            if (insideFactory) {
                continue;
            }

            if (!field.isInside(candidateX, candidateY)) {
                continue;
            }

            Cell& cell = field.getCell(candidateX, candidateY);

            if (!cell.isPassable() || cell.isOccupied()) {
                continue;
            }

            spawnX = candidateX;
            spawnY = candidateY;
            return true;
        }
    }

    return false;
}


int RobotFactory::getX() const {
    return x;
}

int RobotFactory::getY() const {
    return y;
}

int RobotFactory::getSpawnInterval() const {
    return spawnInterval;
}

int RobotFactory::getTurnsPassed() const {
    return turnsPassed;
}

bool RobotFactory::setTurnsPassed(int value) {
    if (value < 0 || value >= spawnInterval) {
        return false;
    }
    turnsPassed = value;
    return true;
}
