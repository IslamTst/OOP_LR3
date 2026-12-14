#include "SaveManager.h"
#include "constants.h"
#include <fstream>
#include <ostream>
#include <istream>
#include <algorithm>
#include <vector>
bool SaveManager::writeRobot(
    std::ostream& output,
    const GameSaveData::RobotData& robot
) const {
    output << "ROBOT "
           << robot.enemy << ' '
           << robot.x << ' ' << robot.y << ' '
           << robot.health << ' ' << robot.maxHealth << ' '
           << robot.attack << ' '
           << robot.energy << ' ' << robot.maxEnergy << ' '
           << robot.speed << ' ' << robot.movementPoints << ' '
           << robot.experience << ' ' << robot.experienceToRankUp << ' '
           << robot.rank << ' ' << robot.visibilityRange << ' '
           << robot.pendingRankChoices << ' '
           << robot.temporaryAttackBonus << ' ' << robot.temporaryAttackTurns << ' '
           << robot.healthItems << ' ' << robot.energyItems << ' ' << robot.attackItems
           << '\n';
    output << "ABILITIES " << robot.abilities.size() << '\n';
    for (const GameSaveData::AbilityData& ability : robot.abilities) {
        output << static_cast<int>(ability.type) << ' '
               << ability.upgradeLevel << '\n';
    }

    output << "STATUSES " << robot.statuses.size() << '\n';
    for (const GameSaveData::StatusData& status : robot.statuses) {
        output << static_cast<int>(status.type) << ' '
               << status.value << '\n';
    }
    return static_cast<bool>(output);
}

bool SaveManager::readRobot(
    std::istream& input,
    GameSaveData::RobotData& robot
) const {
    std::string label;
    if (!(input >> label) || label != "ROBOT") {
        return false;
    }
    if (!(input >> robot.enemy
          >> robot.x >> robot.y
          >> robot.health >> robot.maxHealth
          >> robot.attack
          >> robot.energy >> robot.maxEnergy
          >> robot.speed >> robot.movementPoints
          >> robot.experience >> robot.experienceToRankUp
          >> robot.rank >> robot.visibilityRange
          >> robot.pendingRankChoices
          >> robot.temporaryAttackBonus >> robot.temporaryAttackTurns
          >> robot.healthItems >> robot.energyItems >> robot.attackItems)) {
        return false;
    }
    int abilityCount = 0;
    if (!(input >> label >> abilityCount) || label != "ABILITIES" ||
        abilityCount < 0 || abilityCount > 4) {
        return false;
    }
    robot.abilities.clear();
    for (int i = 0; i < abilityCount; ++i) {
        int type = 0;
        int upgradeLevel = 0;
        if (!(input >> type >> upgradeLevel) ||
            type < 0 || type > 3 || upgradeLevel < 0 || upgradeLevel > 100) {
            return false;
        }
        robot.abilities.push_back({static_cast<AbilityType>(type), upgradeLevel});
    }
    int statusCount = 0;
    if (!(input >> label >> statusCount) || label != "STATUSES" ||
        statusCount < 0 || statusCount > 64) {
        return false;
    }
    robot.statuses.clear();
    for (int i = 0; i < statusCount; ++i) {
        int type = 0;
        int value = 0;
        if (!(input >> type >> value) || type < 0 || type > 6 || value < 0) {
            return false;
        }
        robot.statuses.push_back({static_cast<StatusType>(type), value});
    }

    return true;
}
bool SaveManager::validateRobot(
    const GameSaveData::RobotData& robot,
    bool expectedEnemy
) {
    if (robot.enemy != expectedEnemy ||
        robot.health < 0 || robot.maxHealth <= 0 || robot.health > robot.maxHealth ||
        robot.attack < 0 || robot.energy < 0 || robot.maxEnergy <= 0 ||
        robot.energy > robot.maxEnergy || robot.speed < 0 ||
        robot.movementPoints < 0 || robot.movementPoints > robot.speed ||
        robot.experience < 0 || robot.experienceToRankUp <= 0 ||
        robot.rank < 1 || robot.visibilityRange < 0 ||
        robot.pendingRankChoices < 0 || robot.temporaryAttackBonus < 0 ||
        robot.temporaryAttackTurns < 0 || robot.healthItems < 0 ||
        robot.energyItems < 0 || robot.attackItems < 0 ||
        robot.abilities.empty() || robot.abilities.size() > 4 ||
        robot.statuses.size() > 4) {
        return false;
    }
    if (expectedEnemy &&
        (robot.healthItems != 0 || robot.energyItems != 0 || robot.attackItems != 0)) {
        return false;
    }
    for (std::size_t i = 0; i < robot.abilities.size(); ++i) {
        int type = static_cast<int>(robot.abilities[i].type);
        if (type < 0 || type > 3 || robot.abilities[i].upgradeLevel < 0 ||
            robot.abilities[i].upgradeLevel > 100) {
            return false;
        }
        for (std::size_t j = i + 1; j < robot.abilities.size(); ++j) {
            if (robot.abilities[i].type == robot.abilities[j].type) {
                return false;
            }
        }
    }
    for (std::size_t i = 0; i < robot.statuses.size(); ++i) {
        int type = static_cast<int>(robot.statuses[i].type);
        if (type < 0 || type > 3 || robot.statuses[i].value <= 0) {
            return false;
        }
        for (std::size_t j = i + 1; j < robot.statuses.size(); ++j) {
            if (robot.statuses[i].type == robot.statuses[j].type) {
                return false;
            }
        }
    }

    return true;
}

bool SaveManager::validate(const GameSaveData& data) {
    if (data.version != 1) {
        return false;
    }

    int mode = static_cast<int>(data.mode);
    int difficulty = static_cast<int>(data.difficulty);
    if (mode < 1 || mode > 3 || difficulty < 1 || difficulty > 3) {
        return false;
    }
    if (data.currentLevel < 1 ||
        data.fieldWidth < GameConstants::MIN_FIELD_SIZE ||
        data.fieldWidth > GameConstants::MAX_FIELD_SIZE ||
        data.fieldHeight < GameConstants::MIN_FIELD_SIZE ||
        data.fieldHeight > GameConstants::MAX_FIELD_SIZE) {
        return false;
    }

    if (static_cast<int>(data.cells.size()) != data.fieldWidth * data.fieldHeight) {
        return false;
    }
    int expectedModifierCount = 0;
    if (data.difficulty == Difficulty::Normal) {
        expectedModifierCount = 1;
    }
    else if (data.difficulty == Difficulty::Hard) {
        expectedModifierCount = 2;
    }
    if (static_cast<int>(data.modifiers.size()) != expectedModifierCount) {
        return false;
    }

    if (data.factoryX < 0 || data.factoryY < 0 ||
        data.factoryX > data.fieldWidth - GameConstants::FACTORY_SIZE ||
        data.factoryY > data.fieldHeight - GameConstants::FACTORY_SIZE) {
        return false;
    }
    int factoryLastX = data.factoryX + GameConstants::FACTORY_SIZE - 1;
    int factoryLastY = data.factoryY + GameConstants::FACTORY_SIZE - 1;
    if (data.factorySpawnInterval < GameConstants::MIN_SPAWN_INTERVAL ||
        data.factoryTurnsPassed < 0 ||
        data.factoryTurnsPassed >= data.factorySpawnInterval) {
        return false;
    }
    for (int y = 0; y < data.fieldHeight; ++y) {
        for (int x = 0; x < data.fieldWidth; ++x) {
            const GameSaveData::CellData& cell = data.cells[y * data.fieldWidth + x];
            bool expectedFactory =
                x >= data.factoryX && x <= factoryLastX &&
                y >= data.factoryY && y <= factoryLastY;
            if (cell.factoryPart != expectedFactory ||
                (cell.factoryPart && cell.passable)) {
                return false;
            }
        }
    }
    for (const GameSaveData::CellData& cell : data.cells) {
        if (cell.movementCost < GameConstants::DEFAULT_CELL_MOVEMENT_COST ||
            cell.statuses.size() > 2) {
            return false;
        }
        for (StatusType status : cell.statuses) {
            int type = static_cast<int>(status);
            if (type < 0 || type > 6) {
                return false;
            }
        }
    }
    for (std::size_t i = 0; i < data.modifiers.size(); ++i) {
        int value = static_cast<int>(data.modifiers[i]);
        if (value < 0 || value > 3) {
            return false;
        }
        for (std::size_t j = i + 1; j < data.modifiers.size(); ++j) {
            if (data.modifiers[i] == data.modifiers[j]) {
                return false;
            }
        }
    }
    if (!validateRobot(data.player, false) || data.player.health <= 0 ||
        data.player.x < 0 || data.player.x >= data.fieldWidth ||
        data.player.y < 0 || data.player.y >= data.fieldHeight) {
        return false;
    }

    int playerCellIndex = data.player.y * data.fieldWidth + data.player.x;
    if (!data.cells[playerCellIndex].passable ||
        data.cells[playerCellIndex].factoryPart) {
        return false;
    }
    std::vector<int> occupiedCells;
    occupiedCells.push_back(playerCellIndex);
    for (const GameSaveData::RobotData& enemy : data.enemies) {
        if (!validateRobot(enemy, true) || enemy.health <= 0 ||
            enemy.x < 0 || enemy.x >= data.fieldWidth ||
            enemy.y < 0 || enemy.y >= data.fieldHeight) {
            return false;
        }
        int enemyCellIndex = enemy.y * data.fieldWidth + enemy.x;
        if (!data.cells[enemyCellIndex].passable ||
            data.cells[enemyCellIndex].factoryPart ||
            std::find(occupiedCells.begin(), occupiedCells.end(), enemyCellIndex) !=
                occupiedCells.end()) {
            return false;
        }
        occupiedCells.push_back(enemyCellIndex);
    }

    return true;
}

bool SaveManager::validateForGame(const GameSaveData& data, GameMode mode, int levelCount) {
    return data.mode == mode &&
           (levelCount == 0 || data.currentLevel <= levelCount) &&
           validate(data);
}
bool SaveManager::save(
    const GameSaveData& data,
    const std::string& fileName
) const {
    lastError.clear();
    if (!validate(data)) {
        lastError = "game state is invalid";
        return false;
    }

    std::ofstream output(fileName);
    if (!output) {
        lastError = "cannot open file for writing";
        return false;
    }
    output << "OOP_LR3_SAVE " << data.version << '\n';
    output << "MODE " << static_cast<int>(data.mode) << '\n';
    output << "DIFFICULTY " << static_cast<int>(data.difficulty) << '\n';
    output << "MODIFIERS " << data.modifiers.size();
    for (DifficultyModifier modifier : data.modifiers) {
        output << ' ' << static_cast<int>(modifier);
    }
    output << '\n';
    output << "LEVEL " << data.currentLevel << '\n';
    output << "ABILITY_USED " << data.abilityUsedThisTurn << '\n';
    output << "FIELD " << data.fieldWidth << ' ' << data.fieldHeight << '\n';
    output << "CELLS " << data.cells.size() << '\n';
    for (const GameSaveData::CellData& cell : data.cells) {
        output << "CELL "
               << cell.passable << ' '
               << cell.movementCost << ' '
               << cell.discovered << ' '
               << cell.factoryPart << ' '
               << cell.statuses.size();
        for (StatusType status : cell.statuses) {
            output << ' ' << static_cast<int>(status);
        }
        output << '\n';
    }
    output << "FACTORY "
           << data.factoryX << ' ' << data.factoryY << ' '
           << data.factorySpawnInterval << ' ' << data.factoryTurnsPassed << '\n';

    output << "PLAYER\n";
    if (!writeRobot(output, data.player)) {
        return false;
    }

    output << "ENEMIES " << data.enemies.size() << '\n';
    for (const GameSaveData::RobotData& enemy : data.enemies) {
        if (!writeRobot(output, enemy)) {
            return false;
        }
    }
    output << "END\n";
    if (!output) {
        lastError = "file write error";
        return false;
    }
    return true;
}

bool SaveManager::load(
    const std::string& fileName,
    GameSaveData& data
) const {
    lastError.clear();
    std::ifstream input(fileName);
    if (!input) {
        lastError = "file does not exist or cannot be opened";
        return false;
    }

    lastError = "save file has invalid format or data";
    GameSaveData temp;
    std::string label;
    if (!(input >> label >> temp.version) || label != "OOP_LR3_SAVE") {
        return false;
    }

    int mode = 0;
    if (!(input >> label >> mode) || label != "MODE" || mode < 1 || mode > 3) {
        return false;
    }
    temp.mode = static_cast<GameMode>(mode);

    int difficulty = 0;
    if (!(input >> label >> difficulty) || label != "DIFFICULTY" ||
        difficulty < 1 || difficulty > 3) {
        return false;
    }
    temp.difficulty = static_cast<Difficulty>(difficulty);
    int modifierCount = 0;
    if (!(input >> label >> modifierCount) || label != "MODIFIERS" ||
        modifierCount < 0 || modifierCount > 4) {
        return false;
    }
    temp.modifiers.clear();
    for (int i = 0; i < modifierCount; ++i) {
        int modifier = 0;
        if (!(input >> modifier) || modifier < 0 || modifier > 3) {
            return false;
        }
        temp.modifiers.push_back(static_cast<DifficultyModifier>(modifier));
    }
    if (!(input >> label >> temp.currentLevel) || label != "LEVEL") {
        return false;
    }
    if (!(input >> label >> temp.abilityUsedThisTurn) || label != "ABILITY_USED") {
        return false;
    }
    if (!(input >> label >> temp.fieldWidth >> temp.fieldHeight) || label != "FIELD") {
        return false;
    }

    if (temp.fieldWidth < GameConstants::MIN_FIELD_SIZE ||
        temp.fieldWidth > GameConstants::MAX_FIELD_SIZE ||
        temp.fieldHeight < GameConstants::MIN_FIELD_SIZE ||
        temp.fieldHeight > GameConstants::MAX_FIELD_SIZE) {
        return false;
    }
    int cellCount = 0;
    if (!(input >> label >> cellCount) || label != "CELLS" ||
        cellCount != temp.fieldWidth * temp.fieldHeight) {
        return false;
    }
    temp.cells.clear();
    for (int i = 0; i < cellCount; ++i) {
        GameSaveData::CellData cell;
        int statusCount = 0;
        if (!(input >> label >> cell.passable >> cell.movementCost
              >> cell.discovered >> cell.factoryPart >> statusCount) ||
            label != "CELL" || statusCount < 0 || statusCount > 2) {
            return false;
        }
        for (int j = 0; j < statusCount; ++j) {
            int status = 0;
            if (!(input >> status) || status < 0 || status > 6) {
                return false;
            }
            cell.statuses.push_back(static_cast<StatusType>(status));
        }
        temp.cells.push_back(cell);
    }
    if (!(input >> label >> temp.factoryX >> temp.factoryY
          >> temp.factorySpawnInterval >> temp.factoryTurnsPassed) ||
        label != "FACTORY") {
        return false;
    }

    if (!(input >> label) || label != "PLAYER") {
        return false;
    }
    if (!readRobot(input, temp.player) || temp.player.enemy) {
        return false;
    }
    int enemyCount = 0;
    if (!(input >> label >> enemyCount) || label != "ENEMIES" ||
        enemyCount < 0 || enemyCount >= cellCount) {
        return false;
    }
    temp.enemies.clear();
    for (int i = 0; i < enemyCount; ++i) {
        GameSaveData::RobotData enemy;
        if (!readRobot(input, enemy)) {
            return false;
        }
        temp.enemies.push_back(enemy);
    }

    if (!(input >> label) || label != "END") {
        return false;
    }

    if (input >> label || !input.eof() || !validate(temp)) {
        return false;
    }

    data = temp;
    lastError.clear();
    return true;
}

const std::string& SaveManager::getLastError() const {
    return lastError;
}
