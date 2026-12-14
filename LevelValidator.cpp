#include "LevelValidator.h"
#include "constants.h"

bool LevelValidator::validate(const LevelData& data) {
    if (!data.isValid() || data.getWidth() < GameConstants::MIN_FIELD_SIZE ||
        data.getWidth() > GameConstants::MAX_FIELD_SIZE ||
        data.getHeight() < GameConstants::MIN_FIELD_SIZE ||
        data.getHeight() > GameConstants::MAX_FIELD_SIZE) {
        return false;
    }

    if (data.getPlayerX() < 0 || data.getPlayerX() >= data.getWidth() ||
        data.getPlayerY() < 0 || data.getPlayerY() >= data.getHeight()) {
        return false;
    }

    // Check bounds before adding the factory size to untrusted coordinates.
    if (data.getFactoryX() < 0 || data.getFactoryY() < 0 ||
        data.getFactoryX() > data.getWidth() - GameConstants::FACTORY_SIZE ||
        data.getFactoryY() > data.getHeight() - GameConstants::FACTORY_SIZE) {
        return false;
    }
    for (int y = 0; y < data.getHeight(); ++y) {
        for (int x = 0; x < data.getWidth(); ++x) {
            const auto& cell = data.getCell(x, y);
            if (cell.movementCost < GameConstants::DEFAULT_CELL_MOVEMENT_COST ||
                cell.statuses.size() > 2) {
                return false;
            }
            for (StatusType status : cell.statuses) {
                int value = static_cast<int>(status);
                if (value < 0 || value >= GameConstants::STATUS_TYPE_COUNT) {
                    return false;
                }
            }
        }
    }

    int factoryLastX = data.getFactoryX() + GameConstants::FACTORY_SIZE - 1;
    int factoryLastY = data.getFactoryY() + GameConstants::FACTORY_SIZE - 1;
    if (data.getFactorySpawnInterval() < GameConstants::MIN_SPAWN_INTERVAL) {
        return false;
    }

    const LevelData::CellData& playerCell =
        data.getCell(data.getPlayerX(), data.getPlayerY());
    if (!playerCell.passable) {
        return false;
    }

    bool playerOnFactory =
        data.getPlayerX() >= data.getFactoryX() &&
        data.getPlayerX() <= factoryLastX &&
        data.getPlayerY() >= data.getFactoryY() &&
        data.getPlayerY() <= factoryLastY;
    if (playerOnFactory) {
        return false;
    }

    const std::vector<LevelData::EnemyData>& enemiesData = data.getEnemies();
    for (std::size_t i = 0; i < enemiesData.size(); ++i) {
        const LevelData::EnemyData& enemy = enemiesData[i];
        if (enemy.x < 0 || enemy.x >= data.getWidth() ||
            enemy.y < 0 || enemy.y >= data.getHeight() || enemy.rank < 1 ||
            !data.getCell(enemy.x, enemy.y).passable) {
            return false;
        }

        if (enemy.x == data.getPlayerX() && enemy.y == data.getPlayerY()) {
            return false;
        }

        bool enemyOnFactory =
            enemy.x >= data.getFactoryX() && enemy.x <= factoryLastX &&
            enemy.y >= data.getFactoryY() && enemy.y <= factoryLastY;
        if (enemyOnFactory) {
            return false;
        }

        for (std::size_t j = i + 1; j < enemiesData.size(); ++j) {
            if (enemy.x == enemiesData[j].x && enemy.y == enemiesData[j].y) {
                return false;
            }
        }
    }

    return !enemiesData.empty();
}
