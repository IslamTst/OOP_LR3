#pragma once

class Robot;

class RobotTargetAbility {
public:
    virtual ~RobotTargetAbility() = default;
    virtual bool use(Robot& user, Robot& target) = 0;
};
