#pragma once

#include <vector>
#include "Position.h"
#include "ability_type.h"
#include "status_type.h"
#include "item_type.h"
#include "GameSaveData.h"

class Ability;
class Status;
class Inventory;
class GameField;

class Robot {
private:
    int health;
    int maxHealth;
    int attack;
    int energy;
    int maxEnergy;
    int speed;
    int movementPoints;
    int experience;
    int experienceToRankUp;
    int rank;
    bool isEnemy;
    Position position;
    int visibilityRange;

    std::vector<Ability*> abilities;
    std::vector<Status*> statuses;
    Inventory* inventory;

    int pendingRankChoices;
    int temporaryAttackBonus;
    int temporaryAttackTurns;

    void rankUp();
    void removeExpiredStatuses();
    void clearAbilities();
    void clearStatusesInternal();
    Status* createStatus(StatusType type, int value);
    bool handleAbilityBlock();

public:
    Robot(bool enemyStatus, int startX, int startY);
    ~Robot();

    int getHealth() const;
    int getMaxHealth() const;
    void changeHealth(int amount);
    void takeDamage(int amount);
    void dealDamage(Robot& other, int amount);
    bool isAlive() const;

    int getEnergy() const;
    int getMaxEnergy() const;
    void changeEnergy(int amount);
    bool spendEnergy(int amount);
    void recoverEnergy();

    int getSpeed() const;
    int getMovementPoints() const;
    void startTurn();
    bool spendMovement(int amount);
    bool canMove() const;

    int getRank() const;
    int getExperience() const;
    int getExperienceToRankUp() const;
    int getAttack() const;

    void addExperience(int amount);
    void interact(Robot& other);

    int getX() const;
    int getY() const;
    int getVisibilityRange() const;
    void setPosition(int xValue, int yValue);

    bool getIsEnemy() const;

    bool addAbility(AbilityType type);
    bool hasAbility(AbilityType type) const;
    int getAbilityCount() const;
    const char* getAbilityName(int index) const;
    int getAbilityEnergyCost(int index) const;
    AbilityType getAbilityType(int index) const;

    bool useSelfAbility(int index);
    bool useAreaAbility(
        int index,
        const std::vector<Robot*>& robots
    );
    bool useRobotTargetAbility(int index, Robot& target);
    bool useCellTargetAbility(
        int index,
        GameField& field,
        int targetX,
        int targetY
    );

    bool upgradeAbility(int index);
    int getAbilityUpgradeLevel(int index) const;

    int getPendingRankChoices() const;
    void completeRankChoice();

    void addStatus(StatusType type, int value = 0);
    bool hasStatus(StatusType type) const;
    int getStatusValue(StatusType type) const;
    void processEndTurnEffects();
    void clearStatuses();

    bool hasInventory() const;
    void addItem(ItemType type);
    bool useItem(ItemType type);
    int getItemCount(ItemType type) const;
    void applyTemporaryAttackBoost(int amount, int turns);

    void prepareForNextLevel(bool keepStatuses);
    void raiseToRank(int targetRank);
    GameSaveData::RobotData createSaveData() const;
    bool restoreFromSaveData(const GameSaveData::RobotData& data);
};