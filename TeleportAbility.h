#pragma once

#include "Ability.h"

#include "CellTargetAbility.h"


class TeleportAbility : public Ability, public CellTargetAbility {
private:
    int energyCost;
    int upgradeLevel;

public:
    TeleportAbility();

    AbilityType getType() const override;
    const char* getName() const override;
    int getEnergyCost() const override;
    int getUpgradeLevel() const override;
    bool use(
        Robot& user,
        GameField& field,
        int targetX,
        int targetY
    ) override;
    void upgrade() override;
};
