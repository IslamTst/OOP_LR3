#include "ShieldStatus.h"

ShieldStatus::ShieldStatus(int amount)
    : shieldAmount(amount > 0 ? amount : 1)
{
}

StatusType ShieldStatus::getType() const {
    return StatusType::Shield;
}

int ShieldStatus::getValue() const {
    return shieldAmount;
}

void ShieldStatus::merge(int value) {
    if (value > 0) {
        shieldAmount += value;
    }
}

int ShieldStatus::absorbDamage(int damage) {
    if (damage <= 0) {
        return 0;
    }

    if (damage >= shieldAmount) {
        int remainingDamage = damage - shieldAmount;
        shieldAmount = 0;
        return remainingDamage;
    }

    shieldAmount -= damage;
    return 0;
}

bool ShieldStatus::isExpired() const {
    return shieldAmount <= 0;
}
