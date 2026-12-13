#include "Inventory.h"
#include "Robot.h"
#include "constants.h"

Inventory::Inventory()
    : healthItems(0),
      energyItems(0),
      attackItems(0)
{
}

void Inventory::addItem(ItemType type) {
    if (type == ItemType::Health) {
        healthItems++;
    }
    else if (type == ItemType::Energy) {
        energyItems++;
    }
    else if (type == ItemType::Attack) {
        attackItems++;
    }
}

bool Inventory::useItem(ItemType type, Robot& robot) {
    if (type == ItemType::Health) {
        if (healthItems <= 0 || robot.getHealth() >= robot.getMaxHealth()) {
            return false;
        }

        healthItems--;
        robot.changeHealth(GameConstants::HEALTH_ITEM_RESTORE);
        return true;
    }

    if (type == ItemType::Energy) {
        if (energyItems <= 0 || robot.getEnergy() >= robot.getMaxEnergy()) {
            return false;
        }

        energyItems--;
        robot.changeEnergy(GameConstants::ENERGY_ITEM_RESTORE);
        return true;
    }

    if (type == ItemType::Attack) {
        if (attackItems <= 0) {
            return false;
        }

        attackItems--;
        robot.applyTemporaryAttackBoost(
            GameConstants::ATTACK_ITEM_BONUS,
            GameConstants::ATTACK_ITEM_DURATION
        );
        return true;
    }

    return false;
}

int Inventory::getCount(ItemType type) const {
    if (type == ItemType::Health) {
        return healthItems;
    }

    if (type == ItemType::Energy) {
        return energyItems;
    }

    if (type == ItemType::Attack) {
        return attackItems;
    }

    return 0;
}


bool Inventory::setCounts(int healthCount, int energyCount, int attackCount) {
    if (healthCount < 0 || energyCount < 0 || attackCount < 0) {
        return false;
    }

    healthItems = healthCount;
    energyItems = energyCount;
    attackItems = attackCount;
    return true;
}
