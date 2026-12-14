#pragma once

#include <vector>
#include "status_type.h"

class Robot;

class Cell {
private:
    bool passable;
    int movementCost;
    Robot* occupant;
    bool discovered;
    bool factoryPart;
    std::vector<StatusType> statuses;

public:
    Cell(bool passableStatus, int movementCostValue);

    bool isPassable() const;
    int getMovementCost() const;

    void setPassable(bool passableStatus);
    void setMovementCost(int movementCostValue);

    bool isOccupied() const;
    Robot* getOccupant() const;
    void setOccupant(Robot* robot);

    bool isDiscovered() const;
    void setDiscovered(bool value);

    bool isFactoryPart() const;
    void setFactoryPart(bool value);

    void addStatus(StatusType type);
    bool takeRandomStatus(StatusType& type);
    bool hasStatuses() const;
    int getStatusCount() const;
    const std::vector<StatusType>& getStatuses() const;
    void clearStatuses();
};
