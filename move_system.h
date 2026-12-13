#pragma once

#include "Robot.h"
#include "game_field.h"
#include "move_result.h"

class MovementSystem {
public:
    bool placeRobot(Robot& robot, GameField& field);
    MoveResult moveRobot(Robot& robot, GameField& field, int dx, int dy);
};
