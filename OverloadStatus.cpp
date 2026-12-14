#include "OverloadStatus.h"

OverloadStatus::OverloadStatus()
    : active(true)
{
}

StatusType OverloadStatus::getType() const {
    return StatusType::Overload;
}

int OverloadStatus::getValue() const {
    return active ? 1 : 0;
}

bool OverloadStatus::blockAbilityAttempt() {
    if (!active) {
        return false;
    }

    active = false;
    return true;
}

bool OverloadStatus::isExpired() const {
    return !active;
}
