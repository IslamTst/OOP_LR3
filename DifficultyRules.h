#pragma once

#include <vector>
#include "difficulty.h"
#include "difficulty_modifier.h"

class DifficultyRules {
private:
    Difficulty difficulty;
    std::vector<DifficultyModifier> modifiers;

public:
    DifficultyRules();
    explicit DifficultyRules(Difficulty value);

    void configure(Difficulty value);
    void setModifiers(const std::vector<DifficultyModifier>& values);

    Difficulty getDifficulty() const;
    const std::vector<DifficultyModifier>& getModifiers() const;
    bool hasModifier(DifficultyModifier modifier) const;
    int getEnemyRankBonus() const;
};
