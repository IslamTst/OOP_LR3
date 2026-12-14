#pragma once

#include "Position.h"
#include "ability_type.h"

enum class EventType {
    RandomStatusApplied,
    AllLevelsCompleted,
    NextLevelFailed,
    NewGameStarted,
    InitialAbilitySelected,
    PlayerInteraction,
    ItemUsed,
    PlayerDied,
    NewAbilityReceived,
    AbilityUpgraded,
    RankChoiceSkipped,
    GameRestored,
    EnemyHeal,
    EnemyInteraction,
    LevelChanged,
    RankIncreased,
    PlayerMoved,
    PlayerAbilityUsed,
    PlayerAbilityOnTarget,
    PlayerTeleported,
    FactorySpawned,
    EnemyTeleported,
    EnemyMoved
};

struct GameEvent {
    EventType type;
    Position from{0, 0};
    Position to{0, 0};
    AbilityType ability = AbilityType::Heal;
    int number = 0;

    GameEvent(EventType typeValue) : type(typeValue) {}
    GameEvent(EventType typeValue, int numberValue)
        : type(typeValue), number(numberValue) {}
    GameEvent(EventType typeValue, Position target)
        : type(typeValue), to(target) {}
    GameEvent(EventType typeValue, Position start, Position target)
        : type(typeValue), from(start), to(target) {}
    GameEvent(EventType typeValue, AbilityType abilityValue, Position target = {0, 0})
        : type(typeValue), to(target), ability(abilityValue) {}
};
