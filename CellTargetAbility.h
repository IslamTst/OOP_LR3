#pragma once

class Robot;
class GameField;

class CellTargetAbility {
public:
    virtual ~CellTargetAbility() = default;
    virtual bool use(
        Robot& user,
        GameField& field,
        int targetX,
        int targetY
    ) = 0;
};
