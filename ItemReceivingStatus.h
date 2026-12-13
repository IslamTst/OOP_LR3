#pragma once

#include "Status.h"
#include "AppliedStatus.h"
#include "item_type.h"

class ItemReceivingStatus : public Status, public AppliedStatus {
private:
    StatusType statusType;
    ItemType itemType;
    bool active;

public:
    ItemReceivingStatus(StatusType type, ItemType item);

    StatusType getType() const override;
    int getValue() const override;
    void onApplied(Robot& robot) override;
    bool isExpired() const override;
};
