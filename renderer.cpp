#include "renderer.h"
#include "item_type.h"
#include "status_type.h"
#include <cstdlib>
#include <iostream>

Renderer::Renderer()
    : mode(RenderMode::Standard),
      emptySymbol(". "),
      wallSymbol("X "),
      terrainSymbol("~ "),
      factorySymbol("F "),
      playerSymbol("P "),
      enemySymbol("E "),
      enemyColor("\033[31m"),
      impassableColor("\033[33m"),
      statusColor("\033[36m"),
      resetColor("\033[0m")
{
}

bool Renderer::isConfigLoaded() const {
    return true;
}

void Renderer::printColored(const std::string& text, const std::string& color) const {
    std::cout << color << text << resetColor;
}

void Renderer::render(const GameField& field, const Robot& player) const {
    for (int y = 0; y < field.getHeight(); ++y) {
        for (int x = 0; x < field.getWidth(); ++x) {
            const Cell& cell = field.getCell(x, y);
            int distanceX = std::abs(x - player.getX());
            int distanceY = std::abs(y - player.getY());
            bool visible =
                distanceX <= player.getVisibilityRange() &&
                distanceY <= player.getVisibilityRange();

            if (!visible) {
                if (!cell.isDiscovered()) {
                    std::cout << "? ";
                    continue;
                }

                if (cell.isFactoryPart()) {
                    if (mode == RenderMode::Impassable) {
                        printColored(factorySymbol, impassableColor);
                    }
                    else {
                        std::cout << factorySymbol;
                    }
                }
                else if (!cell.isPassable()) {
                    if (mode == RenderMode::Impassable) {
                        printColored(wallSymbol, impassableColor);
                    }
                    else {
                        std::cout << wallSymbol;
                    }
                }
                else if (cell.getMovementCost() > 1) {
                    std::cout << terrainSymbol;
                }
                else {
                    std::cout << "? ";
                }
                continue;
            }

            std::string symbol = emptySymbol;
            if (cell.isFactoryPart()) {
                symbol = factorySymbol;
            }
            else if (!cell.isPassable()) {
                symbol = wallSymbol;
            }
            else if (cell.isOccupied()) {
                Robot* robot = cell.getOccupant();
                symbol = robot->getIsEnemy() ? enemySymbol : playerSymbol;
            }
            else if (cell.getMovementCost() > 1) {
                symbol = terrainSymbol;
            }

            bool highlighted = false;
            if (mode == RenderMode::Enemies &&
                cell.isOccupied() && cell.getOccupant()->getIsEnemy()) {
                printColored(symbol, enemyColor);
                highlighted = true;
            }
            else if (mode == RenderMode::Impassable &&
                     (!cell.isPassable() || cell.isFactoryPart())) {
                printColored(symbol, impassableColor);
                highlighted = true;
            }
            else if (mode == RenderMode::StatusCells && cell.hasStatuses()) {
                printColored(symbol, statusColor);
                highlighted = true;
            }

            if (!highlighted) {
                std::cout << symbol;
            }
        }
        std::cout << '\n';
    }
}

void Renderer::renderStatus(const Robot& player) const {
    std::cout << "HP: " << player.getHealth() << "/" << player.getMaxHealth()
              << " | Energy: " << player.getEnergy() << "/" << player.getMaxEnergy()
              << " | Movement: " << player.getMovementPoints() << "/" << player.getSpeed()
              << " | Attack: " << player.getAttack()
              << " | Rank: " << player.getRank()
              << " | XP: " << player.getExperience()
              << "/" << player.getExperienceToRankUp()
              << '\n';

    if (player.hasStatus(StatusType::Slow)) {
        std::cout << "Slow: " << player.getStatusValue(StatusType::Slow) << " turn(s) ";
    }
    if (player.hasStatus(StatusType::Overload)) {
        std::cout << "Overload ";
    }
    if (player.hasStatus(StatusType::Burning)) {
        std::cout << "Burning: " << player.getStatusValue(StatusType::Burning) << " turn(s) ";
    }
    if (player.hasStatus(StatusType::Shield)) {
        std::cout << "Shield: " << player.getStatusValue(StatusType::Shield) << ' ';
    }
    std::cout << '\n';
}

void Renderer::renderResult(bool playerWon) const {
    std::cout << (playerWon ? "You win!\n" : "Game over!\n");
}

void Renderer::renderHelp() const {
    std::cout << "Commands are configured in controls.cfg. "
              << "Default: W/A/S/D move, U ability, I inventory, M render mode, "
              << "E end turn, V save, L load, Q menu.\n";
}

void Renderer::renderAbilities(const Robot& robot) const {
    std::cout << "Abilities:\n";
    for (int i = 0; i < robot.getAbilityCount(); ++i) {
        std::cout << i + 1 << ". " << robot.getAbilityName(i)
                  << " (energy " << robot.getAbilityEnergyCost(i)
                  << ", upgrade " << robot.getAbilityUpgradeLevel(i) << ")\n";
    }
}

void Renderer::renderInventory(const Robot& robot) const {
    std::cout << "Inventory:\n"
              << "1. Health item: " << robot.getItemCount(ItemType::Health) << '\n'
              << "2. Energy item: " << robot.getItemCount(ItemType::Energy) << '\n'
              << "3. Attack item: " << robot.getItemCount(ItemType::Attack) << '\n';
}

void Renderer::renderInitialAbilityMenu() const {
    std::cout << "Choose ability:\n"
              << "1. Area attack\n"
              << "2. Ranged attack\n"
              << "3. Heal\n"
              << "4. Teleport\n";
}

void Renderer::renderRankMenu(bool canChooseNewAbility, bool canUpgrade) const {
    std::cout << "Rank up choice:\n";
    if (canChooseNewAbility) {
        std::cout << "1. Get new ability\n";
    }
    if (canUpgrade) {
        std::cout << "2. Upgrade existing ability\n";
    }
    if (!canChooseNewAbility && !canUpgrade) {
        std::cout << "Difficulty modifier blocks ability upgrades. Choice skipped.\n";
    }
}

void Renderer::renderMessage(const std::string& message) const {
    std::cout << message << '\n';
}

void Renderer::renderMainMenu() const {
    std::cout << "\n=== OOP game ===\n"
              << "1. New game\n"
              << "2. Load save\n"
              << "3. Exit\n";
}

void Renderer::renderGameModeMenu() const {
    std::cout << "Game mode:\n"
              << "1. Fixed levels from file\n"
              << "2. Random levels\n"
              << "3. Infinite mode\n";
}

void Renderer::renderDifficultyMenu() const {
    std::cout << "Difficulty:\n"
              << "1. Easy (no random modifiers)\n"
              << "2. Normal (1 modifier, stronger enemies)\n"
              << "3. Hard (2 modifiers, stronger enemies)\n";
}

void Renderer::renderVisualModeMenu() const {
    std::cout << "Visualization:\n"
              << "1. Standard\n"
              << "2. Configurable from render.cfg\n";
}

void Renderer::renderLogFileModeMenu() const {
    std::cout << "Logging files:\n"
              << "1. All enabled logs in game.log\n"
              << "2. Info and errors in separate files\n";
}

void Renderer::renderLogLevelQuestion(LogLevel level) const {
    std::cout << "Enable ";
    if (level == LogLevel::ProgramInfo) std::cout << "program info";
    else if (level == LogLevel::GameInfo) std::cout << "game info";
    else if (level == LogLevel::ProgramError) std::cout << "program errors";
    else std::cout << "game errors";
    std::cout << " logging? (y/n)\n";
}

void Renderer::renderLevelInfo(int level, GameMode gameMode) const {
    std::cout << "Level " << level << " | mode: ";
    if (gameMode == GameMode::Fixed) std::cout << "fixed";
    else if (gameMode == GameMode::Random) std::cout << "random";
    else std::cout << "infinite";
    std::cout << '\n';
}

void Renderer::renderDifficultyInfo(
    Difficulty difficulty,
    const std::vector<DifficultyModifier>& modifiers
) const {
    std::cout << "Difficulty: ";
    if (difficulty == Difficulty::Easy) std::cout << "easy";
    else if (difficulty == Difficulty::Normal) std::cout << "normal";
    else std::cout << "hard";
    std::cout << '\n';

    if (modifiers.empty()) {
        std::cout << "Modifiers: none\n";
        return;
    }

    std::cout << "Modifiers:\n";
    for (DifficultyModifier modifier : modifiers) {
        if (modifier == DifficultyModifier::OneAbilityPerTurn) {
            std::cout << "- only one ability use per turn\n";
        }
        else if (modifier == DifficultyModifier::RandomStatusEachTurn) {
            std::cout << "- random status at the start of each player turn\n";
        }
        else if (modifier == DifficultyModifier::KeepStatusesBetweenLevels) {
            std::cout << "- statuses persist between levels\n";
        }
        else {
            std::cout << "- ability upgrades are disabled\n";
        }
    }
}

void Renderer::renderAbilityTargetPrompt(bool coordinatesNeeded) const {
    if (coordinatesNeeded) {
        std::cout << "Enter target X Y:\n";
    }
}

void Renderer::renderItemMenu() const {
    std::cout << "Choose item: 1 - health, 2 - energy, 3 - attack\n";
}

void Renderer::renderNumberError(int minimum, int maximum) const {
    std::cout << "Enter a number from " << minimum << " to " << maximum << ".\n";
}

void Renderer::renderYesNoError() const {
    std::cout << "Enter y or n.\n";
}

void Renderer::nextMode() {
    if (mode == RenderMode::Standard) mode = RenderMode::Enemies;
    else if (mode == RenderMode::Enemies) mode = RenderMode::Impassable;
    else if (mode == RenderMode::Impassable) mode = RenderMode::StatusCells;
    else mode = RenderMode::Standard;
}

void Renderer::renderCurrentMode() const {
    std::cout << "Render mode: ";
    if (mode == RenderMode::Standard) std::cout << "standard\n";
    else if (mode == RenderMode::Enemies) std::cout << "enemy highlight\n";
    else if (mode == RenderMode::Impassable) std::cout << "impassable highlight\n";
    else std::cout << "status-cell highlight\n";
}
