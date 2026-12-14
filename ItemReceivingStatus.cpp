#include "ItemReceivingStatus.h"
#include "Robot.h"

ItemReceivingStatus::ItemReceivingStatus(StatusType type, ItemType item)
    : statusType(type),
      itemType(item),
      active(true)
{
}

StatusType ItemReceivingStatus::getType() const {
    return statusType;
}

int ItemReceivingStatus::getValue() const {
    return 1;
}

void ItemReceivingStatus::onApplied(Robot& robot) {
    if (!robot.getIsEnemy()) {
        robot.addItem(itemType);
    }

    active = false;
}

bool ItemReceivingStatus::isExpired() const {
    return !active;
}
