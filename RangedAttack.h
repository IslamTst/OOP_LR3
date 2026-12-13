#pragma once

#include "Ability.h"
#include "RobotTargetAbility.h"

class RangedAttack : public Ability, public RobotTargetAbility {
private:
    int damageBonus;
    int upgradeLevel;

public:
    RangedAttack();

    AbilityType getType() const override;
    const char* getName() const override;
    int getEnergyCost() const override;
    int getUpgradeLevel() const override;
    bool use(Robot& user, Robot& target) override;
    void upgrade() override;
};
