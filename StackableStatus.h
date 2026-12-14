#pragma once

class StackableStatus {
public:
    virtual ~StackableStatus() = default;
    virtual void merge(int value) = 0;
};
