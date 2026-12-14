#include "EventText.h"

namespace {
std::string pointText(const Position& position) {
    return "(" + std::to_string(position.getX()) + "," +
           std::to_string(position.getY()) + ")";
}

const char* abilityName(AbilityType ability) {
    switch (ability) {
        case AbilityType::AreaAttack: return "Area attack";
        case AbilityType::RangedAttack: return "Ranged attack";
        case AbilityType::Heal: return "Heal";
        case AbilityType::Teleport: return "Teleport";
    }
    return "Unknown ability";
}
}

std::string eventText(const GameEvent& event) {
    switch (event.type) {
        case EventType::RandomStatusApplied: return "Random status was applied to the player";
        case EventType::AllLevelsCompleted: return "All levels completed";
        case EventType::NextLevelFailed: return "Failed to load next level";
        case EventType::NewGameStarted: return "New game started";
        case EventType::InitialAbilitySelected: return "Player selected initial ability";
        case EventType::PlayerInteraction: return "Player interacted with another robot";
        case EventType::ItemUsed: return "Player used an inventory item";
        case EventType::PlayerDied: return "Player died";
        case EventType::NewAbilityReceived: return "Player received a new ability";
        case EventType::AbilityUpgraded: return "Player upgraded an ability";
        case EventType::RankChoiceSkipped: return "Rank choice skipped";
        case EventType::GameRestored: return "Game state restored from save";
        case EventType::EnemyHeal: return "Enemy used Heal";
        case EventType::EnemyInteraction: return "Enemy interacted with the player";
        case EventType::LevelChanged:
            return "Transitioned to level " + std::to_string(event.number);
        case EventType::RankIncreased:
            return "Player rank increased to " + std::to_string(event.number);
        case EventType::PlayerMoved:
            return "Player moved from " + pointText(event.from) + " to " + pointText(event.to);
        case EventType::PlayerAbilityUsed:
            return std::string("Player used ") + abilityName(event.ability);
        case EventType::PlayerAbilityOnTarget:
            return std::string("Player used ") + abilityName(event.ability) + " on " + pointText(event.to);
        case EventType::PlayerTeleported:
            return std::string("Player used ") + abilityName(event.ability) + " to " + pointText(event.to);
        case EventType::FactorySpawned:
            return "Factory created a new enemy at " + pointText(event.to);
        case EventType::EnemyTeleported:
            return "Enemy used Teleport to " + pointText(event.to);
        case EventType::EnemyMoved:
            return "Enemy moved from " + pointText(event.from) + " to " + pointText(event.to);
    }
    return "Unknown event";
}

const char* actionText(ActionResult result) {
    switch (result) {
        case ActionResult::None: return "";
        case ActionResult::LevelCouldNotBeCreated: return "Level could not be created";
        case ActionResult::NewGameStarted: return "New game started";
        case ActionResult::InitialAbilityCannotBeSelectedNow: return "Initial ability cannot be selected now";
        case ActionResult::InitialAbilitySelected: return "Initial ability selected";
        case ActionResult::PlayerMoved: return "Player moved";
        case ActionResult::PlayerInteractedWithAnotherRobot: return "Player interacted with another robot";
        case ActionResult::MovementBlockedByStatus: return "Movement blocked by status";
        case ActionResult::CannotMoveOutsideTheField: return "Cannot move outside the field";
        case ActionResult::CannotMoveToAnImpassableCell: return "Cannot move to an impassable cell";
        case ActionResult::NotEnoughMovementPoints: return "Not enough movement points";
        case ActionResult::OnlyOneAbilityCanBeUsedPerTurn: return "Only one ability can be used per turn";
        case ActionResult::AbilityUsed: return "Ability used";
        case ActionResult::AbilityCouldNotBeUsed: return "Ability could not be used";
        case ActionResult::AbilityTargetIsOutsideTheField: return "Ability target is outside the field";
        case ActionResult::ThereIsNoRobotOnTheTargetCell: return "There is no robot on the target cell";
        case ActionResult::AbilityTargetIsInvalidOrEnergyIsInsufficient: return "Ability target is invalid or energy is insufficient";
        case ActionResult::TeleportTargetIsInvalidOrEnergyIsInsufficient: return "Teleport target is invalid or energy is insufficient";
        case ActionResult::ItemUsed: return "Item used";
        case ActionResult::PlayerDied: return "Player died";
        case ActionResult::TurnEnded: return "Turn ended";
        case ActionResult::NewAbilityCannotBeSelected: return "New ability cannot be selected";
        case ActionResult::NewAbilityAdded: return "New ability added";
        case ActionResult::AbilityCannotBeUpgraded: return "Ability cannot be upgraded";
        case ActionResult::AbilityUpgraded: return "Ability upgraded";
        case ActionResult::RankChoiceSkippedByDifficultyModifier: return "Rank choice skipped by difficulty modifier";
        case ActionResult::SaveDataDoesNotMatchThisGameModeOrIsInvalid: return "Save data does not match this game mode or is invalid";
        case ActionResult::FactoryStateInSaveIsInvalid: return "Factory state in save is invalid";
        case ActionResult::PlayerStateInSaveIsInvalid: return "Player state in save is invalid";
        case ActionResult::EnemyStateInSaveIsInvalid: return "Enemy state in save is invalid";
        case ActionResult::GameLoaded: return "Game loaded";
        case ActionResult::AbilityCouldNotBeAdded: return "Ability could not be added";
        case ActionResult::ItemCannotBeUsed: return "Item cannot be used";
    }
    return "Unknown action result";
}
