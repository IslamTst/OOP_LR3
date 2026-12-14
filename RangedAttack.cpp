#include "RangedAttack.h"
#include "Robot.h"
#include "constants.h"
#include "status_type.h"
#include <cstdlib>

RangedAttack::RangedAttack()
    : damageBonus(GameConstants::RANGED_ATTACK_INITIAL_BONUS),
      upgradeLevel(0)
{
}

AbilityType RangedAttack::getType() const {
    return AbilityType::RangedAttack;
}


const char* RangedAttack::getName() const {
    return "Ranged attack";
}


int RangedAttack::getEnergyCost() const {
    return GameConstants::RANGED_ATTACK_ENERGY_COST;
}

int RangedAttack::getUpgradeLevel() const {
    return upgradeLevel;
}

bool RangedAttack::use(Robot& user, Robot& target) {
    if (&target == &user || !target.isAlive()) {
        return false;
    }

    int distanceX = std::abs(target.getX() - user.getX());
    int distanceY = std::abs(target.getY() - user.getY());

    if (distanceX > GameConstants::RANGED_ATTACK_RADIUS ||
        distanceY > GameConstants::RANGED_ATTACK_RADIUS) {
        return false;
    }

    if (!user.spendEnergy(getEnergyCost())) {
        return false;
    }

    user.dealDamage(target, user.getAttack() + damageBonus);

    if (target.isAlive()) {
        target.addStatus(
            StatusType::Burning,
            GameConstants::BURNING_DEFAULT_TURNS
        );
    }

    return true;
}

void RangedAttack::upgrade() {
    damageBonus += GameConstants::RANGED_ATTACK_DAMAGE_UPGRADE;
    upgradeLevel++;
}
