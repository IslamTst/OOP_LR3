#pragma once

#include "Ability.h"
#include "SelfAbility.h"

class HealAbility : public Ability, public SelfAbility {
private:
    int healAmount;
    int upgradeLevel;

public:
    HealAbility();

    AbilityType getType() const override;
    const char* getName() const override;
    int getEnergyCost() const override;
    int getUpgradeLevel() const override;
    bool use(Robot& user) override;
    void upgrade() override;
};
