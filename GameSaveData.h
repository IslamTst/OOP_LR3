#pragma once

#include <vector>
#include "game_mode.h"
#include "difficulty.h"
#include "difficulty_modifier.h"
#include "ability_type.h"
#include "status_type.h"

class GameSaveData {
public:
    struct AbilityData {
        AbilityType type;
        int upgradeLevel;
    };

    struct StatusData {
        StatusType type;
        int value;
    };



    struct RobotData {
        bool enemy;
        int x;
        int y;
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
        int visibilityRange;
        int pendingRankChoices;
        int temporaryAttackBonus;
        int temporaryAttackTurns;
        int healthItems;
        int energyItems;
        int attackItems;
        std::vector<AbilityData> abilities;
        std::vector<StatusData> statuses;
    };


    struct CellData {
        bool passable;
        int movementCost;
        bool discovered;
        bool factoryPart;
        std::vector<StatusType> statuses;
    };

    int version = 1;
    GameMode mode = GameMode::Random;
    Difficulty difficulty = Difficulty::Easy;
    std::vector<DifficultyModifier> modifiers;
    int currentLevel = 1;
    bool abilityUsedThisTurn = false;

    int fieldWidth = 0;
    int fieldHeight = 0;
    std::vector<CellData> cells;


    
    int factoryX = 0;
    int factoryY = 0;
    int factorySpawnInterval = 1;
    int factoryTurnsPassed = 0;

    RobotData player{};
    std::vector<RobotData> enemies;
};
