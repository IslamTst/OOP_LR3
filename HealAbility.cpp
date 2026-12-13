#include "HealAbility.h"
#include "Robot.h"
#include "constants.h"
#include "status_type.h"
#include <algorithm>

HealAbility::HealAbility()
    : healAmount(GameConstants::ABILITY_HEAL_AMOUNT),
      upgradeLevel(0)
{
}

AbilityType HealAbility::getType() const {
    return AbilityType::Heal;
}

const char* HealAbility::getName() const {
    return "Heal";
}

int HealAbility::getEnergyCost() const {
    return GameConstants::HEAL_ABILITY_ENERGY_COST;
}

int HealAbility::getUpgradeLevel() const {
    return upgradeLevel;
}

bool HealAbility::use(Robot& user) {
    if (!user.spendEnergy(getEnergyCost())) {
        return false;
    }

    int missingHealth = user.getMaxHealth() - user.getHealth();
    int restoredHealth = std::min(missingHealth, healAmount);
    int overflow = healAmount - restoredHealth;

    user.changeHealth(restoredHealth);

    if (overflow > 0) {
        user.addStatus(StatusType::Shield, overflow);
    }

    return true;
}

void HealAbility::upgrade() {
    healAmount += GameConstants::HEAL_ABILITY_UPGRADE;
    upgradeLevel++;
}
