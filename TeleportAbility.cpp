#include "TeleportAbility.h"
#include "Robot.h"
#include "game_field.h"
#include "constants.h"
#include "status_type.h"
#include <cstdlib>

TeleportAbility::TeleportAbility()
    : energyCost(GameConstants::TELEPORT_ENERGY_COST),
      upgradeLevel(0)
{
}

AbilityType TeleportAbility::getType() const {
    return AbilityType::Teleport;
}

const char* TeleportAbility::getName() const {
    return "Teleport";
}

int TeleportAbility::getEnergyCost() const {
    return energyCost;
}



int TeleportAbility::getUpgradeLevel() const {
    return upgradeLevel;
}

bool TeleportAbility::use(
    Robot& user,
    GameField& field,
    int targetX,
    int targetY
) {
    if (!field.isInside(targetX, targetY)) {
        return false;
    }

    int distanceX = std::abs(targetX - user.getX());
    int distanceY = std::abs(targetY - user.getY());

    if ((distanceX == 0 && distanceY == 0) ||
        distanceX > GameConstants::TELEPORT_RADIUS ||
        distanceY > GameConstants::TELEPORT_RADIUS) {
        return false;
    }


    Cell& targetCell = field.getCell(targetX, targetY);

    if (!targetCell.isPassable() || targetCell.isOccupied()) {
        return false;
    }

    
    if (!user.spendEnergy(getEnergyCost())) {
        return false;
    }

    field.getCell(user.getX(), user.getY()).setOccupant(nullptr);
    targetCell.setOccupant(&user);
    user.setPosition(targetX, targetY);

    StatusType statusType;
    if (targetCell.takeRandomStatus(statusType)) {
        user.addStatus(statusType);
    }

    return true;
}

void TeleportAbility::upgrade() {
    energyCost -= GameConstants::TELEPORT_COST_REDUCTION;
    upgradeLevel++;

    if (energyCost < GameConstants::MIN_ABILITY_ENERGY_COST) {
        energyCost = GameConstants::MIN_ABILITY_ENERGY_COST;
    }
}
