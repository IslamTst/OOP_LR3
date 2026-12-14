#pragma once

#include "Status.h"
#include "AbilityBlockingStatus.h"

class OverloadStatus : public Status, public AbilityBlockingStatus {
private:
    bool active;

public:
    OverloadStatus();

    StatusType getType() const override;
    int getValue() const override;
    bool blockAbilityAttempt() override;
    bool isExpired() const override;
};
