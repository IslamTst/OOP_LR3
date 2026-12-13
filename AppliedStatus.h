#pragma once

class Robot;

class AppliedStatus {
public:
    virtual ~AppliedStatus() = default;
    virtual void onApplied(Robot& robot) = 0;
};
