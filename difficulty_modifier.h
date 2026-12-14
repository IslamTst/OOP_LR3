#pragma once

enum class DifficultyModifier {
    OneAbilityPerTurn = 0,
    RandomStatusEachTurn = 1,
    KeepStatusesBetweenLevels = 2,
    NoAbilityUpgrade = 3
};
