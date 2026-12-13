#pragma once

#include "ability_type.h"

class Ability {
public:
    virtual ~Ability() = 0;
    virtual AbilityType getType() const = 0;
    virtual const char* getName() const = 0;
    virtual int getEnergyCost() const = 0;
    virtual int getUpgradeLevel() const = 0;
    virtual void upgrade() = 0;
};
