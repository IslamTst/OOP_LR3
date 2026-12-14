#pragma once

#include <vector>

class Robot;

class AreaAbility {
public:
    virtual ~AreaAbility() = default;
    virtual bool use(
        Robot& user,
        const std::vector<Robot*>& robots
    ) = 0;
};
