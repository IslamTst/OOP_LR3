#include "DifficultyRules.h"
#include <cstdlib>

DifficultyRules::DifficultyRules()
    : difficulty(Difficulty::Easy)
{
}

DifficultyRules::DifficultyRules(Difficulty value)
    : difficulty(Difficulty::Easy)
{
    configure(value);
}



void DifficultyRules::configure(Difficulty value) {
    difficulty = value;
    modifiers.clear();

    int modifierCount = 0;
    if (difficulty == Difficulty::Normal) {
        modifierCount = 1;
    }
    else if (difficulty == Difficulty::Hard) {
        modifierCount = 2;
    }

    while (static_cast<int>(modifiers.size()) < modifierCount) {
        DifficultyModifier candidate = static_cast<DifficultyModifier>(std::rand() % 4);
        bool exists = false;

        for (DifficultyModifier modifier : modifiers) {
            if (modifier == candidate) {
                exists = true;
                break;
            }
        }

        if (!exists) {
            modifiers.push_back(candidate);
        }
    }
}



void DifficultyRules::setModifiers(const std::vector<DifficultyModifier>& values) {
    modifiers = values;
}

Difficulty DifficultyRules::getDifficulty() const {
    return difficulty;
}

const std::vector<DifficultyModifier>& DifficultyRules::getModifiers() const {
    return modifiers;
}


bool DifficultyRules::hasModifier(DifficultyModifier modifier) const {
    for (DifficultyModifier value : modifiers) {
        if (value == modifier) {
            return true;
        }
    }
    return false;
}



int DifficultyRules::getEnemyRankBonus() const {
    if (difficulty == Difficulty::Normal) {
        return 1;
    }
    if (difficulty == Difficulty::Hard) {
        return 2;
    }
    return 0;
}
