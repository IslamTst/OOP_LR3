#pragma once

#include "Status.h"
#include "StackableStatus.h"
#include "RobotTurnEndStatus.h"

class BurningStatus : public Status,
                      public StackableStatus,
                      public RobotTurnEndStatus {
private:
    int turnsRemaining;

public:
    explicit BurningStatus(int turns);

    StatusType getType() const override;
    int getValue() const override;
    void merge(int value) override;
    void onTurnEnd(Robot& robot) override;
    bool isExpired() const override;
};
