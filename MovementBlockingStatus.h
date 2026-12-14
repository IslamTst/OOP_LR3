#pragma once

class MovementBlockingStatus {
public:
    virtual ~MovementBlockingStatus() = default;
    virtual bool blocksMovement() const = 0;
};
