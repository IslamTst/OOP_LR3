#include "SlowStatus.h"

SlowStatus::SlowStatus(int turns)
    : turnsRemaining(turns > 0 ? turns : 1)
{
}

StatusType SlowStatus::getType() const {
    return StatusType::Slow;
}

int SlowStatus::getValue() const {
    return turnsRemaining;
}

void SlowStatus::merge(int value) {
    if (value > 0) {
        turnsRemaining += value;
    }
}

void SlowStatus::onTurnEnd() {
    if (turnsRemaining > 0) {
        turnsRemaining--;
    }
}

bool SlowStatus::blocksMovement() const {
    return turnsRemaining > 0;
}

bool SlowStatus::isExpired() const {
    return turnsRemaining <= 0;
}
