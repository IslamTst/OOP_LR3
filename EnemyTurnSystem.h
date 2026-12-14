#pragma once

#include "GameEvent.h"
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
        std::vector<GameEvent>& events
    ) const;

public:
    std::vector<GameEvent> playTurn(
        Robot& enemy,
        Robot& player,
        GameField& field,
        MovementSystem& movementSystem
    ) const;
};
