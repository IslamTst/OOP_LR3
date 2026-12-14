#include "Cell.h"
#include "constants.h"
#include <cstdlib>

Cell::Cell(bool passableStatus, int movementCostValue)
    : passable(passableStatus),
      movementCost(movementCostValue),
      occupant(nullptr),
      discovered(false),
      factoryPart(false)
{
    if (movementCost < GameConstants::DEFAULT_CELL_MOVEMENT_COST) {
        movementCost = GameConstants::DEFAULT_CELL_MOVEMENT_COST;
    }
}


bool Cell::isPassable() const {
    return passable;
}

int Cell::getMovementCost() const {
    return movementCost;
}

void Cell::setPassable(bool passableStatus) {
    passable = passableStatus;
}

void Cell::setMovementCost(int movementCostValue) {
    if (movementCostValue >= GameConstants::DEFAULT_CELL_MOVEMENT_COST) {
        movementCost = movementCostValue;
    }
}

bool Cell::isOccupied() const {
    return occupant != nullptr;
}

Robot* Cell::getOccupant() const {
    return occupant;
}

void Cell::setOccupant(Robot* robot) {
    occupant = robot;
}

bool Cell::isDiscovered() const {
    return discovered;
}


void Cell::setDiscovered(bool value) {
    discovered = value;
}

bool Cell::isFactoryPart() const {
    return factoryPart;
}


void Cell::setFactoryPart(bool value) {
    factoryPart = value;
}

void Cell::addStatus(StatusType type) {
    statuses.push_back(type);
}

bool Cell::takeRandomStatus(StatusType& type) {
    if (statuses.empty()) {
        return false;
    }

    int index = std::rand() % static_cast<int>(statuses.size());
    type = statuses[index];
    statuses.erase(statuses.begin() + index);
    return true;
}

bool Cell::hasStatuses() const {
    return !statuses.empty();
}

int Cell::getStatusCount() const {
    return static_cast<int>(statuses.size());
}


const std::vector<StatusType>& Cell::getStatuses() const {
    return statuses;
}

void Cell::clearStatuses() {
    statuses.clear();
}
