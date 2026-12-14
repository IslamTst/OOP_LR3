#pragma once

#include <algorithm>
#include <cstdlib>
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
#include "LevelValidator.h"
#include "SaveManager.h"
#include "GameEvent.h"
#include "ActionResult.h"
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
    ActionResult lastResult = ActionResult::None;
    bool lastActionGameError;
    std::vector<GameEvent> recentEvents;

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

    void setActionResult(ActionResult result, bool gameError) {
        lastResult = result;
        lastActionGameError = gameError;
    }

    void addEvent(const GameEvent& event) {
        recentEvents.push_back(event);
    }

    void beginAction() {
        recentEvents.clear();
        lastResult = ActionResult::None;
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


    bool applyLevelData(const LevelData& data, bool keepPlayer) {
        if (!LevelValidator::validate(data)) {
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
            setActionResult(ActionResult::LevelCouldNotBeCreated, true);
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
            addEvent(EventType::RandomStatusApplied);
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
            addEvent(EventType::AllLevelsCompleted);
            return true;
        }

        ++currentLevel;
        if (!loadLevel(currentLevel, true)) {
            finished = true;
            won = false;
            addEvent(EventType::NextLevelFailed);
            return true;
        }

        addEvent({EventType::LevelChanged, currentLevel});
        beginPlayerTurn();
        return true;
    }
    void playEnemyTurns() {
        for (Robot* enemy : enemies) {
            if (!enemy->isAlive() || player == nullptr || !player->isAlive()) {
                continue;
            }

            std::vector<GameEvent> events = enemyTurnSystem.playTurn(
                *enemy,
                *player,
                field,
                movementSystem
            );
            for (const GameEvent& event : events) {
                addEvent(event);
            }
            clearDeadOccupants();
        }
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
        addEvent(EventType::NewGameStarted);
        setActionResult(ActionResult::NewGameStarted, false);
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

    ActionResult getLastActionResult() const {
        return lastResult;
    }

    bool lastActionIsGameError() const {
        return lastActionGameError;
    }

    const std::vector<GameEvent>& getRecentEvents() const {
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
            setActionResult(ActionResult::InitialAbilityCannotBeSelectedNow, true);
            return false;
        }
        bool added = player->addAbility(type);
        setActionResult(added ? ActionResult::InitialAbilitySelected : ActionResult::AbilityCouldNotBeAdded, !added);
        if (added) {
            addEvent(EventType::InitialAbilitySelected);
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
            setActionResult(ActionResult::PlayerMoved, false);
            addEvent({EventType::PlayerMoved, {oldX, oldY},
                      {player->getX(), player->getY()}});
        }
        else if (result == MoveResult::Interaction) {
            setActionResult(ActionResult::PlayerInteractedWithAnotherRobot, false);
            addEvent(EventType::PlayerInteraction);
        }
        else if (result == MoveResult::BlockedByStatus) {
            setActionResult(ActionResult::MovementBlockedByStatus, true);
        }
        else if (result == MoveResult::OutsideField) {
            setActionResult(ActionResult::CannotMoveOutsideTheField, true);
        }
        else if (result == MoveResult::Impassable) {
            setActionResult(ActionResult::CannotMoveToAnImpassableCell, true);
        }
        else {
            setActionResult(ActionResult::NotEnoughMovementPoints, true);
        }
        if (player->getRank() > oldRank) {
            addEvent({EventType::RankIncreased, player->getRank()});
        }

        advanceLevelIfNeeded();
        return result;
    }

    bool useSelfAbility(int index) {
        beginAction();
        if (difficultyRules.hasModifier(DifficultyModifier::OneAbilityPerTurn) &&
            abilityUsedThisTurn) {
            setActionResult(ActionResult::OnlyOneAbilityCanBeUsedPerTurn, true);
            return false;
        }
        bool used = player->useSelfAbility(index);
        if (used) {
            abilityUsedThisTurn = true;
            setActionResult(ActionResult::AbilityUsed, false);
            addEvent({EventType::PlayerAbilityUsed, player->getAbilityType(index)});
        }
        else {
            setActionResult(ActionResult::AbilityCouldNotBeUsed, true);
        }
        return used;
    }
    bool useAreaAbility(int index) {
        beginAction();
        if (difficultyRules.hasModifier(DifficultyModifier::OneAbilityPerTurn) &&
            abilityUsedThisTurn) {
            setActionResult(ActionResult::OnlyOneAbilityCanBeUsedPerTurn, true);
            return false;
        }
        int oldRank = player->getRank();
        bool used = player->useAreaAbility(index, robots);
        clearDeadOccupants();
        if (used) {
            abilityUsedThisTurn = true;
            setActionResult(ActionResult::AbilityUsed, false);
            addEvent({EventType::PlayerAbilityUsed, player->getAbilityType(index)});
        }
        else {
            setActionResult(ActionResult::AbilityCouldNotBeUsed, true);
        }
        if (player->getRank() > oldRank) {
            addEvent({EventType::RankIncreased, player->getRank()});
        }
        advanceLevelIfNeeded();
        return used;
    }
    bool useRobotTargetAbility(int index, int targetX, int targetY) {
        beginAction();
        if (difficultyRules.hasModifier(DifficultyModifier::OneAbilityPerTurn) &&
            abilityUsedThisTurn) {
            setActionResult(ActionResult::OnlyOneAbilityCanBeUsedPerTurn, true);
            return false;
        }
        if (!field.isInside(targetX, targetY)) {
            setActionResult(ActionResult::AbilityTargetIsOutsideTheField, true);
            return false;
        }
        Cell& cell = field.getCell(targetX, targetY);
        if (!cell.isOccupied()) {
            setActionResult(ActionResult::ThereIsNoRobotOnTheTargetCell, true);
            return false;
        }
        int oldRank = player->getRank();
        bool used = player->useRobotTargetAbility(index, *cell.getOccupant());
        clearDeadOccupants();
        if (used) {
            abilityUsedThisTurn = true;
            setActionResult(ActionResult::AbilityUsed, false);
            addEvent({EventType::PlayerAbilityOnTarget, player->getAbilityType(index),
                      {targetX, targetY}});
        }
        else {
            setActionResult(ActionResult::AbilityTargetIsInvalidOrEnergyIsInsufficient, true);
        }
        if (player->getRank() > oldRank) {
            addEvent({EventType::RankIncreased, player->getRank()});
        }
        advanceLevelIfNeeded();
        return used;
    }
    bool useCellTargetAbility(int index, int targetX, int targetY) {
        beginAction();
        if (difficultyRules.hasModifier(DifficultyModifier::OneAbilityPerTurn) &&
            abilityUsedThisTurn) {
            setActionResult(ActionResult::OnlyOneAbilityCanBeUsedPerTurn, true);
            return false;
        }
        bool used = player->useCellTargetAbility(index, field, targetX, targetY);
        updateVisibility();
        if (used) {
            abilityUsedThisTurn = true;
            setActionResult(ActionResult::AbilityUsed, false);
            addEvent({EventType::PlayerTeleported, player->getAbilityType(index),
                      {targetX, targetY}});
        }
        else {
            setActionResult(ActionResult::TeleportTargetIsInvalidOrEnergyIsInsufficient, true);
        }
        return used;
    }
    bool useItem(ItemType type) {
        beginAction();
        bool used = player->useItem(type);
        setActionResult(used ? ActionResult::ItemUsed : ActionResult::ItemCannotBeUsed, !used);
        if (used) {
            addEvent(EventType::ItemUsed);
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
            setActionResult(ActionResult::PlayerDied, false);
            addEvent(EventType::PlayerDied);
            return;
        }

        if (advanceLevelIfNeeded()) {
            if (!lastActionGameError) {
                setActionResult(ActionResult::TurnEnded, false);
            }
            return;
        }
        playEnemyTurns();
        if (!player->isAlive()) {
            finished = true;
            won = false;
            setActionResult(ActionResult::PlayerDied, false);
            addEvent(EventType::PlayerDied);
            return;
        }

        if (advanceLevelIfNeeded()) {
            if (!lastActionGameError) {
                setActionResult(ActionResult::TurnEnded, false);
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
                    addEvent({EventType::FactorySpawned, Position(spawnX, spawnY)});
                }
            }
        }
        beginPlayerTurn();
        setActionResult(ActionResult::TurnEnded, false);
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
            setActionResult(ActionResult::NewAbilityCannotBeSelected, true);
            return false;
        }
        player->completeRankChoice();
        setActionResult(ActionResult::NewAbilityAdded, false);
        addEvent(EventType::NewAbilityReceived);
        return true;
    }
    bool upgradeAbility(int index) {
        beginAction();
        if (!canUpgradeAbilities() || !player->upgradeAbility(index)) {
            setActionResult(ActionResult::AbilityCannotBeUpgraded, true);
            return false;
        }
        player->completeRankChoice();
        setActionResult(ActionResult::AbilityUpgraded, false);
        addEvent(EventType::AbilityUpgraded);
        return true;
    }
    void skipRankChoice() {
        beginAction();
        if (hasPendingRankChoice()) {
            player->completeRankChoice();
            setActionResult(ActionResult::RankChoiceSkippedByDifficultyModifier, false);
            addEvent(EventType::RankChoiceSkipped);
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
        if (!SaveManager::validateForGame(data, levelGenerator.getMode(), LevelCount)) {
            setActionResult(ActionResult::SaveDataDoesNotMatchThisGameModeOrIsInvalid, true);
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
            setActionResult(ActionResult::FactoryStateInSaveIsInvalid, true);
            return false;
        }
        Robot* newPlayer = new Robot(false, data.player.x, data.player.y);
        if (!newPlayer->restoreFromSaveData(data.player) ||
            !movementSystem.placeRobot(*newPlayer, newField)) {
            delete newPlayer;
            setActionResult(ActionResult::PlayerStateInSaveIsInvalid, true);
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
            setActionResult(ActionResult::EnemyStateInSaveIsInvalid, true);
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

        setActionResult(ActionResult::GameLoaded, false);
        addEvent(EventType::GameRestored);
        return true;
    }
};
