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

    virtual void render(const GameField& field, const Robot& player) const;
    virtual void renderStatus(const Robot& player) const;
    virtual void renderResult(bool playerWon) const;
    virtual void renderHelp() const;
    virtual void renderAbilities(const Robot& robot) const;
    virtual void renderInventory(const Robot& robot) const;
    virtual void renderInitialAbilityMenu() const;
    virtual void renderRankMenu(bool canChooseNewAbility, bool canUpgrade) const;
    virtual void renderMessage(const std::string& message) const;
    virtual void renderMainMenu() const;
    virtual void renderGameModeMenu() const;
    virtual void renderDifficultyMenu() const;
    virtual void renderVisualModeMenu() const;
    virtual void renderLogFileModeMenu() const;
    virtual void renderLogLevelQuestion(LogLevel level) const;
    virtual void renderLevelInfo(int level, GameMode gameMode) const;
    virtual void renderDifficultyInfo(
        Difficulty difficulty,
        const std::vector<DifficultyModifier>& modifiers
    ) const;
    virtual void renderAbilityTargetPrompt(bool coordinatesNeeded) const;
    virtual void renderItemMenu() const;
    virtual void renderNumberError(int minimum, int maximum) const;
    virtual void renderYesNoError() const;

    virtual void nextMode();
    virtual void renderCurrentMode() const;
};
