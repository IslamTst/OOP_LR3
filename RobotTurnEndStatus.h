#pragma once

class Robot;

class RobotTurnEndStatus {
public:
    virtual ~RobotTurnEndStatus() = default;
    virtual void onTurnEnd(Robot& robot) = 0;
};
