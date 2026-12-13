#pragma once

class AbilityBlockingStatus {
public:
    virtual ~AbilityBlockingStatus() = default;
    virtual bool blockAbilityAttempt() = 0;
};
