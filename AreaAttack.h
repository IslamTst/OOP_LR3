#pragma once

#include "Ability.h"
#include "AreaAbility.h"

class AreaAttack : public Ability, public AreaAbility {
private:
    int radius;
    int upgradeLevel;

public:
    AreaAttack();

    AbilityType getType() const override;
    const char* getName() const override;
    int getEnergyCost() const override;
    int getUpgradeLevel() const override;
    bool use(
        Robot& user,
        const std::vector<Robot*>& robots
    ) override;
    void upgrade() override;
};
