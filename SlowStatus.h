#pragma once

#include "Status.h"
#include "StackableStatus.h"
#include "SimpleTurnEndStatus.h"
#include "MovementBlockingStatus.h"

class SlowStatus : public Status,
                   public StackableStatus,
                   public SimpleTurnEndStatus,
                   public MovementBlockingStatus {
private:
    int turnsRemaining;

public:
    explicit SlowStatus(int turns);

    StatusType getType() const override;
    int getValue() const override;
    void merge(int value) override;
    void onTurnEnd() override;
    bool blocksMovement() const override;
    bool isExpired() const override;
};
