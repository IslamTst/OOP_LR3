#pragma once

#include <string>
#include <vector>
#include "Robot.h"
#include "game_field.h"
#include "move_system.h"

class EnemyTurnSystem {
private:
    void tryAbility(
        Robot& enemy,
        Robot& player,
        GameField& field,
        std::vector<std::string>& events
    ) const;

public:
    std::vector<std::string> playTurn(
        Robot& enemy,
        Robot& player,
        GameField& field,
        MovementSystem& movementSystem
    ) const;
};
