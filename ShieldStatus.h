#pragma once

#include "Status.h"
#include "StackableStatus.h"
#include "DamageAbsorbingStatus.h"

class ShieldStatus : public Status,
                     public StackableStatus,
                     public DamageAbsorbingStatus {
private:
    int shieldAmount;

public:
    explicit ShieldStatus(int amount);

    StatusType getType() const override;
    int getValue() const override;
    void merge(int value) override;
    int absorbDamage(int damage) override;
    bool isExpired() const override;
};
