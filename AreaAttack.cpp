#include "AreaAttack.h"
#include "Robot.h"
#include "constants.h"
#include "status_type.h"
#include <cstdlib>

AreaAttack::AreaAttack()
    : radius(GameConstants::AREA_ATTACK_RADIUS),
      upgradeLevel(0)
{
}

AbilityType AreaAttack::getType() const {
    return AbilityType::AreaAttack;
}

const char* AreaAttack::getName() const {
    return "Area attack";
}

int AreaAttack::getEnergyCost() const {
    return GameConstants::AREA_ATTACK_ENERGY_COST;
}

int AreaAttack::getUpgradeLevel() const {
    return upgradeLevel;
}

bool AreaAttack::use(
    Robot& user,
    const std::vector<Robot*>& robots
) {
    if (!user.spendEnergy(getEnergyCost())) {
        return false;
    }

    for (Robot* robot : robots) {
        if (robot == nullptr || robot == &user || !robot->isAlive()) {
            continue;
        }

        int distanceX = std::abs(robot->getX() - user.getX());
        int distanceY = std::abs(robot->getY() - user.getY());

        if (distanceX <= radius && distanceY <= radius) {
            user.dealDamage(*robot, user.getAttack());

            if (robot->isAlive()) {
                robot->addStatus(StatusType::Overload);
            }
        }
    }

    return true;
}

void AreaAttack::upgrade() {
    radius += GameConstants::AREA_ATTACK_RADIUS_UPGRADE;
    upgradeLevel++;
}
