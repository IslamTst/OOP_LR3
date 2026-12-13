#pragma once

#include "game_field.h"

class RobotFactory {
private:
    int x;
    int y;
    int spawnInterval;
    int turnsPassed;

public:
    RobotFactory();
    RobotFactory(int xValue, int yValue, int spawnIntervalValue);

    void configure(int xValue, int yValue, int spawnIntervalValue);

    bool placeOnField(GameField& field);
    bool updateTurn();
    bool findSpawnPosition(GameField& field, int& spawnX, int& spawnY) const;

    int getX() const;
    int getY() const;
    int getSpawnInterval() const;
    int getTurnsPassed() const;
    bool setTurnsPassed(int value);
};
