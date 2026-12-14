#pragma once

class Robot;

class SelfAbility {
public:
    virtual ~SelfAbility() = default;
    virtual bool use(Robot& user) = 0;
};
