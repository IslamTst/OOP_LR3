#pragma once

#include <algorithm>
#include <cstdlib>
#include <string>
#include <vector>

#include "Robot.h"
#include "game_field.h"
#include "move_system.h"
#include "robot_factory.h"
#include "ability_type.h"
#include "status_type.h"
#include "item_type.h"
#include "DifficultyRules.h"
#include "LevelData.h"
#include "GameSaveData.h"
#include "move_result.h"
#include "EnemyTurnSystem.h"
#include "constants.h"

template<typename LevelGenerator, int LevelCount>
class Game {
private:
    LevelGenerator levelGenerator;
    int currentLevel;
    GameField field;
    Robot* player;
    std::vector<Robot*> enemies;
    std::vector<Robot*> robots;
    MovementSystem movementSystem;
    EnemyTurnSystem enemyTurnSystem;
    RobotFactory factory;
    DifficultyRules difficultyRules;

    bool initialized;
    bool finished;
    bool won;
    bool abilityUsedThisTurn;
    std::string lastMessage;
    bool lastActionGameError;
    std::vector<std::string> recentEvents;

    void clearAllRobots() {
        for (Robot* robot : robots) {
            delete robot;
        }
        robots.clear();
        enemies.clear();
        player = nullptr;
    }

    void clearEnemies() {
        for (Robot* enemy : enemies) {
            for (std::vector<Robot*>::iterator it = robots.begin(); it != robots.end(); ++it) {
                if (*it == enemy) {
                    robots.erase(it);
                    break;
                }
            }
            delete enemy;
        }
        enemies.clear();
    }

    Robot* createRobot(bool enemyStatus, int x, int y, int targetRank) {
        Robot* robot = new Robot(enemyStatus, x, y);
        if (enemyStatus) {
            robot->raiseToRank(std::max(1, targetRank));
            if (std::rand() % 2 == 0) {
                robot->addAbility(AbilityType::Heal);
            }
            else {
                robot->addAbility(AbilityType::Teleport);
            }
        }
        robots.push_back(robot);
        if (enemyStatus) {
            enemies.push_back(robot);
        }
        return robot;
    }

    void setActionResult(const std::string& message, bool gameError) {
        lastMessage = message;
        lastActionGameError = gameError;
    }

    void addEvent(const std::string& event) {
        recentEvents.push_back(event);
    }

    void beginAction() {
        recentEvents.clear();
        lastMessage.clear();
        lastActionGameError = false;
    }

    bool hasNextLevel() const {
        if constexpr (LevelCount == 0) {
            return true;
        }
        return currentLevel < LevelCount;
    }

    StatusType randomGameplayStatus() const {
        return static_cast<StatusType>(std::rand() % 4);
    }

    void updateVisibility() {
        if (player == nullptr) {
            return;
        }

        for (int y = 0; y < field.getHeight(); ++y) {
            for (int x = 0; x < field.getWidth(); ++x) {
                int distanceX = std::abs(x - player->getX());
                int distanceY = std::abs(y - player->getY());
                bool visible =
                    distanceX <= player->getVisibilityRange() &&
                    distanceY <= player->getVisibilityRange();

                if (!visible) {
                    continue;
                }

                Cell& cell = field.getCell(x, y);
                if (!cell.isPassable() ||
                    cell.getMovementCost() > GameConstants::DEFAULT_CELL_MOVEMENT_COST ||
                    cell.isFactoryPart()) {
                    cell.setDiscovered(true);
                }
            }
        }
    }

    bool validateLevelData(const LevelData& data) const {
        if (!data.isValid()) {
            return false;
        }

        if (data.getPlayerX() < 0 || data.getPlayerX() >= data.getWidth() ||
            data.getPlayerY() < 0 || data.getPlayerY() >= data.getHeight()) {
            return false;
        }

        int factoryLastX = data.getFactoryX() + GameConstants::FACTORY_SIZE - 1;
        int factoryLastY = data.getFactoryY() + GameConstants::FACTORY_SIZE - 1;
        if (data.getFactoryX() < 0 || data.getFactoryY() < 0 ||
            factoryLastX >= data.getWidth() || factoryLastY >= data.getHeight() ||
            data.getFactorySpawnInterval() < GameConstants::MIN_SPAWN_INTERVAL) {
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

    bool applyLevelData(const LevelData& data, bool keepPlayer) {
        if (!validateLevelData(data)) {
            return false;
        }

        GameField newField(data.getWidth(), data.getHeight());
        for (int y = 0; y < data.getHeight(); ++y) {
            for (int x = 0; x < data.getWidth(); ++x) {
                const LevelData::CellData& source = data.getCell(x, y);
                Cell& target = newField.getCell(x, y);
                target.setPassable(source.passable);
                target.setMovementCost(source.movementCost);
                target.clearStatuses();
                for (StatusType status : source.statuses) {
                    target.addStatus(status);
                }
            }
        }

        RobotFactory newFactory;
        newFactory.configure(
            data.getFactoryX(),
            data.getFactoryY(),
            data.getFactorySpawnInterval()
        );
        if (!newFactory.placeOnField(newField)) {
            return false;
        }

        if (!newField.getCell(data.getPlayerX(), data.getPlayerY()).isPassable() ||
            newField.getCell(data.getPlayerX(), data.getPlayerY()).isOccupied()) {
            return false;
        }

        for (const LevelData::EnemyData& enemy : data.getEnemies()) {
            if (!newField.getCell(enemy.x, enemy.y).isPassable()) {
                return false;
            }
            if (enemy.x == data.getPlayerX() && enemy.y == data.getPlayerY()) {
                return false;
            }
        }

        if (keepPlayer) {
            clearEnemies();
            field = newField;
            factory = newFactory;
            player->setPosition(data.getPlayerX(), data.getPlayerY());
            player->prepareForNextLevel(
                difficultyRules.hasModifier(
                    DifficultyModifier::KeepStatusesBetweenLevels
                )
            );
            if (!movementSystem.placeRobot(*player, field)) {
                return false;
            }
        }
        else {
            clearAllRobots();
            field = newField;
            factory = newFactory;
            player = createRobot(
                false,
                data.getPlayerX(),
                data.getPlayerY(),
                GameConstants::INITIAL_RANK
            );
            if (!movementSystem.placeRobot(*player, field)) {
                return false;
            }
        }

        int rankBonus = difficultyRules.getEnemyRankBonus();
        for (const LevelData::EnemyData& enemyData : data.getEnemies()) {
            Robot* enemy = createRobot(
                true,
                enemyData.x,
                enemyData.y,
                enemyData.rank + rankBonus
            );
            if (!movementSystem.placeRobot(*enemy, field)) {
                return false;
            }
        }

        updateVisibility();
        return true;
    }

    bool loadLevel(int levelNumber, bool keepPlayer) {
        LevelData data = levelGenerator.createLevel(levelNumber);
        if (!applyLevelData(data, keepPlayer)) {
            setActionResult("Level could not be created", true);
            return false;
        }
        return true;
    }

    void beginPlayerTurn() {
        if (player == nullptr || !player->isAlive()) {
            return;
        }

        player->startTurn();
        abilityUsedThisTurn = false;

        if (difficultyRules.hasModifier(DifficultyModifier::RandomStatusEachTurn)) {
            StatusType status = randomGameplayStatus();
            player->addStatus(status);
            addEvent("Random status was applied to the player");
        }

        updateVisibility();
    }

    void clearDeadOccupants() {
        for (Robot* robot : robots) {
            if (robot->isAlive()) {
                continue;
            }

            int x = robot->getX();
            int y = robot->getY();
            if (!field.isInside(x, y)) {
                continue;
            }

            Cell& cell = field.getCell(x, y);
            if (cell.getOccupant() == robot) {
                cell.setOccupant(nullptr);
            }
        }
    }

    bool advanceLevelIfNeeded() {
        if (!isLevelComplete() || finished) {
            return false;
        }

        if (!hasNextLevel()) {
            finished = true;
            won = true;
            addEvent("All levels completed");
            return true;
        }

        ++currentLevel;
        if (!loadLevel(currentLevel, true)) {
            finished = true;
            won = false;
            addEvent("Failed to load next level");
            return true;
        }

        addEvent("Transitioned to level " + std::to_string(currentLevel));
        beginPlayerTurn();
        return true;
    }

    void playEnemyTurns() {
        for (Robot* enemy : enemies) {
            if (!enemy->isAlive() || player == nullptr || !player->isAlive()) {
                continue;
            }

            std::vector<std::string> events = enemyTurnSystem.playTurn(
                *enemy,
                *player,
                field,
                movementSystem
            );
            for (const std::string& event : events) {
                addEvent(event);
            }
            clearDeadOccupants();
        }
    }

    bool validateSaveState(const GameSaveData& data) const {
        int difficultyValue = static_cast<int>(data.difficulty);
        if (data.mode != levelGenerator.getMode() ||
            difficultyValue < 1 || difficultyValue > 3 ||
            data.currentLevel < 1) {
            return false;
        }
        if constexpr (LevelCount != 0) {
            if (data.currentLevel > LevelCount) {
                return false;
            }
        }
        if (data.fieldWidth < GameConstants::MIN_FIELD_SIZE ||
            data.fieldWidth > GameConstants::MAX_FIELD_SIZE ||
            data.fieldHeight < GameConstants::MIN_FIELD_SIZE ||
            data.fieldHeight > GameConstants::MAX_FIELD_SIZE ||
            static_cast<int>(data.cells.size()) != data.fieldWidth * data.fieldHeight ||
            data.player.enemy || data.player.health <= 0) {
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

        int factoryLastX = data.factoryX + GameConstants::FACTORY_SIZE - 1;
        int factoryLastY = data.factoryY + GameConstants::FACTORY_SIZE - 1;
        if (data.factoryX < 0 || data.factoryY < 0 ||
            factoryLastX >= data.fieldWidth || factoryLastY >= data.fieldHeight ||
            data.factorySpawnInterval < GameConstants::MIN_SPAWN_INTERVAL ||
            data.factoryTurnsPassed < 0 ||
            data.factoryTurnsPassed >= data.factorySpawnInterval) {
            return false;
        }

        for (std::size_t i = 0; i < data.modifiers.size(); ++i) {
            int modifierValue = static_cast<int>(data.modifiers[i]);
            if (modifierValue < 0 || modifierValue > 3) {
                return false;
            }
            for (std::size_t j = i + 1; j < data.modifiers.size(); ++j) {
                if (data.modifiers[i] == data.modifiers[j]) {
                    return false;
                }
            }
        }

        if (data.player.x < 0 || data.player.x >= data.fieldWidth ||
            data.player.y < 0 || data.player.y >= data.fieldHeight) {
            return false;
        }

        int playerIndex = data.player.y * data.fieldWidth + data.player.x;
        if (!data.cells[playerIndex].passable || data.cells[playerIndex].factoryPart) {
            return false;
        }

        std::vector<int> occupied;
        occupied.push_back(playerIndex);
        for (const GameSaveData::RobotData& enemy : data.enemies) {
            if (!enemy.enemy || enemy.x < 0 || enemy.x >= data.fieldWidth ||
                enemy.y < 0 || enemy.y >= data.fieldHeight || enemy.health <= 0) {
                return false;
            }
            int cellIndex = enemy.y * data.fieldWidth + enemy.x;
            if (!data.cells[cellIndex].passable || data.cells[cellIndex].factoryPart ||
                std::find(occupied.begin(), occupied.end(), cellIndex) != occupied.end()) {
                return false;
            }
            occupied.push_back(cellIndex);
        }

        for (int y = 0; y < data.fieldHeight; ++y) {
            for (int x = 0; x < data.fieldWidth; ++x) {
                bool expectedFactory =
                    x >= data.factoryX &&
                    x < data.factoryX + GameConstants::FACTORY_SIZE &&
                    y >= data.factoryY &&
                    y < data.factoryY + GameConstants::FACTORY_SIZE;
                bool savedFactory = data.cells[y * data.fieldWidth + x].factoryPart;
                if (expectedFactory != savedFactory) {
                    return false;
                }
            }
        }

        return true;
    }

public:
    Game()
        : levelGenerator(),
          currentLevel(1),
          field(GameConstants::MIN_FIELD_SIZE, GameConstants::MIN_FIELD_SIZE),
          player(nullptr),
          difficultyRules(),
          initialized(false),
          finished(false),
          won(false),
          abilityUsedThisTurn(false),
          lastActionGameError(false)
    {
    }

    ~Game() {
        clearAllRobots();
    }

    bool startNewGame(Difficulty difficulty) {
        beginAction();
        clearAllRobots();
        difficultyRules.configure(difficulty);
        currentLevel = 1;
        initialized = false;
        finished = false;
        won = false;
        abilityUsedThisTurn = false;

        if (!loadLevel(currentLevel, false)) {
            return false;
        }

        initialized = true;
        beginPlayerTurn();
        addEvent("New game started");
        setActionResult("New game started", false);
        return true;
    }

    GameMode getMode() const {
        return levelGenerator.getMode();
    }

    int getCurrentLevel() const {
        return currentLevel;
    }

    bool isInitialized() const {
        return initialized;
    }

    bool isFinished() const {
        return finished;
    }

    bool hasWon() const {
        return won;
    }

    const GameField& getField() const {
        return field;
    }

    const Robot& getPlayer() const {
        return *player;
    }

    Robot& getPlayer() {
        return *player;
    }

    const std::string& getLastMessage() const {
        return lastMessage;
    }

    bool lastActionIsGameError() const {
        return lastActionGameError;
    }

    const std::vector<std::string>& getRecentEvents() const {
        return recentEvents;
    }

    Difficulty getDifficulty() const {
        return difficultyRules.getDifficulty();
    }

    const std::vector<DifficultyModifier>& getDifficultyModifiers() const {
        return difficultyRules.getModifiers();
    }

    bool isLevelComplete() const {
        for (Robot* enemy : enemies) {
            if (enemy->isAlive()) {
                return false;
            }
        }
        return true;
    }

    bool addInitialAbility(AbilityType type) {
        beginAction();
        if (player == nullptr || player->getAbilityCount() != 0) {
            setActionResult("Initial ability cannot be selected now", true);
            return false;
        }
        bool added = player->addAbility(type);
        setActionResult(added ? "Initial ability selected" : "Ability could not be added", !added);
        if (added) {
            addEvent("Player selected initial ability");
        }
        return added;
    }

    AbilityType getPlayerAbilityType(int index) const {
        return player->getAbilityType(index);
    }

    MoveResult movePlayer(int dx, int dy) {
        beginAction();
        int oldX = player->getX();
        int oldY = player->getY();
        int oldRank = player->getRank();

        MoveResult result = movementSystem.moveRobot(*player, field, dx, dy);
        clearDeadOccupants();
        updateVisibility();

        if (result == MoveResult::Success) {
            setActionResult("Player moved", false);
            addEvent(
                "Player moved from (" + std::to_string(oldX) + "," +
                std::to_string(oldY) + ") to (" +
                std::to_string(player->getX()) + "," +
                std::to_string(player->getY()) + ")"
            );
        }
        else if (result == MoveResult::Interaction) {
            setActionResult("Player interacted with another robot", false);
            addEvent("Player interacted with another robot");
        }
        else if (result == MoveResult::BlockedByStatus) {
            setActionResult("Movement blocked by status", true);
        }
        else if (result == MoveResult::OutsideField) {
            setActionResult("Cannot move outside the field", true);
        }
        else if (result == MoveResult::Impassable) {
            setActionResult("Cannot move to an impassable cell", true);
        }
        else {
            setActionResult("Not enough movement points", true);
        }

        if (player->getRank() > oldRank) {
            addEvent("Player rank increased to " + std::to_string(player->getRank()));
        }

        advanceLevelIfNeeded();
        return result;
    }

    bool useSelfAbility(int index) {
        beginAction();
        if (difficultyRules.hasModifier(DifficultyModifier::OneAbilityPerTurn) &&
            abilityUsedThisTurn) {
            setActionResult("Only one ability can be used per turn", true);
            return false;
        }

        bool used = player->useSelfAbility(index);
        if (used) {
            abilityUsedThisTurn = true;
            setActionResult("Ability used", false);
            addEvent("Player used " + std::string(player->getAbilityName(index)));
        }
        else {
            setActionResult("Ability could not be used", true);
        }
        return used;
    }

    bool useAreaAbility(int index) {
        beginAction();
        if (difficultyRules.hasModifier(DifficultyModifier::OneAbilityPerTurn) &&
            abilityUsedThisTurn) {
            setActionResult("Only one ability can be used per turn", true);
            return false;
        }

        int oldRank = player->getRank();
        bool used = player->useAreaAbility(index, robots);
        clearDeadOccupants();
        if (used) {
            abilityUsedThisTurn = true;
            setActionResult("Ability used", false);
            addEvent("Player used " + std::string(player->getAbilityName(index)));
        }
        else {
            setActionResult("Ability could not be used", true);
        }

        if (player->getRank() > oldRank) {
            addEvent("Player rank increased to " + std::to_string(player->getRank()));
        }
        advanceLevelIfNeeded();
        return used;
    }

    bool useRobotTargetAbility(int index, int targetX, int targetY) {
        beginAction();
        if (difficultyRules.hasModifier(DifficultyModifier::OneAbilityPerTurn) &&
            abilityUsedThisTurn) {
            setActionResult("Only one ability can be used per turn", true);
            return false;
        }
        if (!field.isInside(targetX, targetY)) {
            setActionResult("Ability target is outside the field", true);
            return false;
        }

        Cell& cell = field.getCell(targetX, targetY);
        if (!cell.isOccupied()) {
            setActionResult("There is no robot on the target cell", true);
            return false;
        }

        int oldRank = player->getRank();
        bool used = player->useRobotTargetAbility(index, *cell.getOccupant());
        clearDeadOccupants();
        if (used) {
            abilityUsedThisTurn = true;
            setActionResult("Ability used", false);
            addEvent(
                "Player used " + std::string(player->getAbilityName(index)) +
                " on (" + std::to_string(targetX) + "," +
                std::to_string(targetY) + ")"
            );
        }
        else {
            setActionResult("Ability target is invalid or energy is insufficient", true);
        }

        if (player->getRank() > oldRank) {
            addEvent("Player rank increased to " + std::to_string(player->getRank()));
        }
        advanceLevelIfNeeded();
        return used;
    }

    bool useCellTargetAbility(int index, int targetX, int targetY) {
        beginAction();
        if (difficultyRules.hasModifier(DifficultyModifier::OneAbilityPerTurn) &&
            abilityUsedThisTurn) {
            setActionResult("Only one ability can be used per turn", true);
            return false;
        }

        bool used = player->useCellTargetAbility(index, field, targetX, targetY);
        updateVisibility();
        if (used) {
            abilityUsedThisTurn = true;
            setActionResult("Ability used", false);
            addEvent(
                "Player used " + std::string(player->getAbilityName(index)) +
                " to (" + std::to_string(targetX) + "," +
                std::to_string(targetY) + ")"
            );
        }
        else {
            setActionResult("Teleport target is invalid or energy is insufficient", true);
        }
        return used;
    }

    bool useItem(ItemType type) {
        beginAction();
        bool used = player->useItem(type);
        setActionResult(used ? "Item used" : "Item cannot be used", !used);
        if (used) {
            addEvent("Player used an inventory item");
        }
        return used;
    }

    void finishPlayerTurn() {
        beginAction();
        if (finished || player == nullptr || !player->isAlive()) {
            return;
        }

        player->processEndTurnEffects();
        clearDeadOccupants();
        if (!player->isAlive()) {
            finished = true;
            won = false;
            setActionResult("Player died", false);
            addEvent("Player died");
            return;
        }

        if (advanceLevelIfNeeded()) {
            if (!lastActionGameError) {
                setActionResult("Turn ended", false);
            }
            return;
        }

        playEnemyTurns();
        if (!player->isAlive()) {
            finished = true;
            won = false;
            setActionResult("Player died", false);
            addEvent("Player died");
            return;
        }

        if (advanceLevelIfNeeded()) {
            if (!lastActionGameError) {
                setActionResult("Turn ended", false);
            }
            return;
        }

        player->recoverEnergy();
        for (Robot* enemy : enemies) {
            if (enemy->isAlive()) {
                enemy->recoverEnergy();
            }
        }

        if (factory.updateTurn()) {
            int spawnX = 0;
            int spawnY = 0;
            if (factory.findSpawnPosition(field, spawnX, spawnY)) {
                Robot* enemy = createRobot(
                    true,
                    spawnX,
                    spawnY,
                    currentLevel + difficultyRules.getEnemyRankBonus()
                );
                if (movementSystem.placeRobot(*enemy, field)) {
                    addEvent(
                        "Factory created a new enemy at (" +
                        std::to_string(spawnX) + "," + std::to_string(spawnY) + ")"
                    );
                }
            }
        }

        beginPlayerTurn();
        setActionResult("Turn ended", false);
    }

    bool hasPendingRankChoice() const {
        return player != nullptr && player->getPendingRankChoices() > 0;
    }

    bool canChooseNewAbility() const {
        return hasPendingRankChoice() && player->getAbilityCount() < 4;
    }

    bool canUpgradeAbilities() const {
        return hasPendingRankChoice() &&
               !difficultyRules.hasModifier(DifficultyModifier::NoAbilityUpgrade) &&
               player->getAbilityCount() > 0;
    }

    bool chooseNewAbility(AbilityType type) {
        beginAction();
        if (!canChooseNewAbility() || !player->addAbility(type)) {
            setActionResult("New ability cannot be selected", true);
            return false;
        }
        player->completeRankChoice();
        setActionResult("New ability added", false);
        addEvent("Player received a new ability");
        return true;
    }

    bool upgradeAbility(int index) {
        beginAction();
        if (!canUpgradeAbilities() || !player->upgradeAbility(index)) {
            setActionResult("Ability cannot be upgraded", true);
            return false;
        }
        player->completeRankChoice();
        setActionResult("Ability upgraded", false);
        addEvent("Player upgraded an ability");
        return true;
    }

    void skipRankChoice() {
        beginAction();
        if (hasPendingRankChoice()) {
            player->completeRankChoice();
            setActionResult("Rank choice skipped by difficulty modifier", false);
            addEvent("Rank choice skipped");
        }
    }

    GameSaveData createSaveData() const {
        GameSaveData data;
        data.mode = levelGenerator.getMode();
        data.difficulty = difficultyRules.getDifficulty();
        data.modifiers = difficultyRules.getModifiers();
        data.currentLevel = currentLevel;
        data.abilityUsedThisTurn = abilityUsedThisTurn;
        data.fieldWidth = field.getWidth();
        data.fieldHeight = field.getHeight();

        for (int y = 0; y < field.getHeight(); ++y) {
            for (int x = 0; x < field.getWidth(); ++x) {
                const Cell& cell = field.getCell(x, y);
                GameSaveData::CellData cellData;
                cellData.passable = cell.isPassable();
                cellData.movementCost = cell.getMovementCost();
                cellData.discovered = cell.isDiscovered();
                cellData.factoryPart = cell.isFactoryPart();
                cellData.statuses = cell.getStatuses();
                data.cells.push_back(cellData);
            }
        }

        data.factoryX = factory.getX();
        data.factoryY = factory.getY();
        data.factorySpawnInterval = factory.getSpawnInterval();
        data.factoryTurnsPassed = factory.getTurnsPassed();
        data.player = player->createSaveData();

        for (Robot* enemy : enemies) {
            if (enemy->isAlive()) {
                data.enemies.push_back(enemy->createSaveData());
            }
        }

        return data;
    }

    bool restoreFromSaveData(const GameSaveData& data) {
        beginAction();
        if (!validateSaveState(data)) {
            setActionResult("Save data does not match this game mode or is invalid", true);
            return false;
        }

        GameField newField(data.fieldWidth, data.fieldHeight);
        for (int y = 0; y < data.fieldHeight; ++y) {
            for (int x = 0; x < data.fieldWidth; ++x) {
                const GameSaveData::CellData& source =
                    data.cells[y * data.fieldWidth + x];
                Cell& target = newField.getCell(x, y);
                target.setPassable(source.passable);
                target.setMovementCost(source.movementCost);
                target.setDiscovered(source.discovered);
                target.setFactoryPart(false);
                target.clearStatuses();
                for (StatusType status : source.statuses) {
                    target.addStatus(status);
                }
            }
        }

        RobotFactory newFactory;
        newFactory.configure(
            data.factoryX,
            data.factoryY,
            data.factorySpawnInterval
        );
        if (!newFactory.placeOnField(newField) ||
            !newFactory.setTurnsPassed(data.factoryTurnsPassed)) {
            setActionResult("Factory state in save is invalid", true);
            return false;
        }

        Robot* newPlayer = new Robot(false, data.player.x, data.player.y);
        if (!newPlayer->restoreFromSaveData(data.player) ||
            !movementSystem.placeRobot(*newPlayer, newField)) {
            delete newPlayer;
            setActionResult("Player state in save is invalid", true);
            return false;
        }

        std::vector<Robot*> newEnemies;
        bool enemyError = false;
        for (const GameSaveData::RobotData& enemyData : data.enemies) {
            Robot* enemy = new Robot(true, enemyData.x, enemyData.y);
            if (!enemy->restoreFromSaveData(enemyData) ||
                !movementSystem.placeRobot(*enemy, newField)) {
                delete enemy;
                enemyError = true;
                break;
            }
            newEnemies.push_back(enemy);
        }

        if (enemyError) {
            for (Robot* enemy : newEnemies) {
                delete enemy;
            }
            delete newPlayer;
            setActionResult("Enemy state in save is invalid", true);
            return false;
        }

        clearAllRobots();
        field = newField;
        factory = newFactory;
        player = newPlayer;
        robots.push_back(player);
        enemies = newEnemies;
        for (Robot* enemy : enemies) {
            robots.push_back(enemy);
        }

        difficultyRules.configure(data.difficulty);
        difficultyRules.setModifiers(data.modifiers);
        currentLevel = data.currentLevel;
        abilityUsedThisTurn = data.abilityUsedThisTurn;
        initialized = true;
        finished = false;
        won = false;
        updateVisibility();

        setActionResult("Game loaded", false);
        addEvent("Game state restored from save");
        return true;
    }
};
