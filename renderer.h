#pragma once

#include <string>
#include <vector>
#include "game_field.h"
#include "Robot.h"
#include "render_mode.h"
#include "game_mode.h"
#include "difficulty.h"
#include "difficulty_modifier.h"
#include "log_level.h"

class Renderer {
protected:
    RenderMode mode;

    std::string emptySymbol;
    std::string wallSymbol;
    std::string terrainSymbol;
    std::string factorySymbol;
    std::string playerSymbol;
    std::string enemySymbol;

    std::string enemyColor;
    std::string impassableColor;
    std::string statusColor;
    std::string resetColor;

    void printColored(const std::string& text, const std::string& color) const;

public:
    Renderer();
    virtual ~Renderer() = default;
    virtual bool isConfigLoaded() const;

    void render(const GameField& field, const Robot& player) const;
    void renderStatus(const Robot& player) const;
    void renderResult(bool playerWon) const;
    void renderHelp() const;
    void renderAbilities(const Robot& robot) const;
    void renderInventory(const Robot& robot) const;
    void renderInitialAbilityMenu() const;
    void renderRankMenu(bool canChooseNewAbility, bool canUpgrade) const;
    void renderMessage(const std::string& message) const;
    void renderMainMenu() const;
    void renderGameModeMenu() const;
    void renderDifficultyMenu() const;
    void renderVisualModeMenu() const;
    void renderLogFileModeMenu() const;
    void renderLogLevelQuestion(LogLevel level) const;
    void renderLevelInfo(int level, GameMode gameMode) const;
    void renderDifficultyInfo(
        Difficulty difficulty,
        const std::vector<DifficultyModifier>& modifiers
    ) const;
    void renderAbilityTargetPrompt(bool coordinatesNeeded) const;
    void renderItemMenu() const;
    void renderNumberError(int minimum, int maximum) const;
    void renderYesNoError() const;

    void nextMode();
    void renderCurrentMode() const;
};
