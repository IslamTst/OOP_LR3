#include "EnemyTurnSystem.h"
#include "ability_type.h"
#include "constants.h"
#include <cstdlib>

void EnemyTurnSystem::tryAbility(
    Robot& enemy,
    Robot& player,
    GameField& field,
    std::vector<std::string>& events
) const {
    if (enemy.getAbilityCount() == 0 || !enemy.isAlive()) {
        return;
    }

    AbilityType type = enemy.getAbilityType(0);
    if (type == AbilityType::Heal) {
        if (enemy.getHealth() >= enemy.getMaxHealth()) {
            return;
        }

        bool used = enemy.useSelfAbility(0);
        if (!used && enemy.getEnergy() >= enemy.getAbilityEnergyCost(0)) {
            used = enemy.useSelfAbility(0);
        }
        if (used) {
            events.push_back("Enemy used Heal");
        }
        return;
    }

    if (type != AbilityType::Teleport) {
        return;
    }

    int bestX = enemy.getX();
    int bestY = enemy.getY();
    int bestDistance =
        std::abs(player.getX() - enemy.getX()) +
        std::abs(player.getY() - enemy.getY());

    for (int y = enemy.getY() - GameConstants::TELEPORT_RADIUS;
         y <= enemy.getY() + GameConstants::TELEPORT_RADIUS; ++y) {
        for (int x = enemy.getX() - GameConstants::TELEPORT_RADIUS;
             x <= enemy.getX() + GameConstants::TELEPORT_RADIUS; ++x) {
            if (!field.isInside(x, y)) {
                continue;
            }

            int distanceX = std::abs(x - enemy.getX());
            int distanceY = std::abs(y - enemy.getY());
            if (distanceX > GameConstants::TELEPORT_RADIUS ||
                distanceY > GameConstants::TELEPORT_RADIUS) {
                continue;
            }

            Cell& cell = field.getCell(x, y);
            if (!cell.isPassable() || cell.isOccupied()) {
                continue;
            }

            int distanceToPlayer =
                std::abs(player.getX() - x) +
                std::abs(player.getY() - y);
            if (distanceToPlayer < bestDistance) {
                bestDistance = distanceToPlayer;
                bestX = x;
                bestY = y;
            }
        }
    }

    if (bestX == enemy.getX() && bestY == enemy.getY()) {
        return;
    }

    bool used = enemy.useCellTargetAbility(0, field, bestX, bestY);
    if (!used && enemy.getEnergy() >= enemy.getAbilityEnergyCost(0)) {
        used = enemy.useCellTargetAbility(0, field, bestX, bestY);
    }
    if (used) {
        events.push_back(
            "Enemy used Teleport to (" + std::to_string(bestX) + "," +
            std::to_string(bestY) + ")"
        );
    }
}

std::vector<std::string> EnemyTurnSystem::playTurn(
    Robot& enemy,
    Robot& player,
    GameField& field,
    MovementSystem& movementSystem
) const {
    std::vector<std::string> events;
    if (!enemy.isAlive() || !player.isAlive()) {
        return events;
    }

    enemy.startTurn();
    tryAbility(enemy, player, field, events);

    while (enemy.getMovementPoints() > 0 && player.isAlive()) {
        int dx = 0;
        int dy = 0;
        if (enemy.getX() < player.getX()) dx = 1;
        else if (enemy.getX() > player.getX()) dx = -1;
        else if (enemy.getY() < player.getY()) dy = 1;
        else if (enemy.getY() > player.getY()) dy = -1;

        if (dx == 0 && dy == 0) {
            break;
        }

        int oldX = enemy.getX();
        int oldY = enemy.getY();
        MoveResult result = movementSystem.moveRobot(enemy, field, dx, dy);
        if (result == MoveResult::Success) {
            events.push_back(
                "Enemy moved from (" + std::to_string(oldX) + "," +
                std::to_string(oldY) + ") to (" +
                std::to_string(enemy.getX()) + "," +
                std::to_string(enemy.getY()) + ")"
            );
        }
        else if (result == MoveResult::Interaction) {
            events.push_back("Enemy interacted with the player");
        }
        else {
            break;
        }
    }

    enemy.processEndTurnEffects();
    return events;
}
