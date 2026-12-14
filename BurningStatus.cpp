#include "BurningStatus.h"
#include "Robot.h"
#include "constants.h"

BurningStatus::BurningStatus(int turns)
    : turnsRemaining(turns > 0 ? turns : 1)
{
}

StatusType BurningStatus::getType() const {
    return StatusType::Burning;
}

int BurningStatus::getValue() const {
    return turnsRemaining;
}

void BurningStatus::merge(int value) {
    if (value > 0) {
        turnsRemaining += value;
    }
}

void BurningStatus::onTurnEnd(Robot& robot) {
    if (turnsRemaining > 0 && robot.isAlive()) {
        robot.takeDamage(GameConstants::BURNING_DAMAGE);
        turnsRemaining--;
    }
}

bool BurningStatus::isExpired() const {
    return turnsRemaining <= 0;
}
