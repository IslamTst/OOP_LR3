#pragma once

#include <string>
#include "input_handler.h"
#include "SaveManager.h"

#include "ability_type.h"
#include "item_type.h"
#include "command_type.h"
#include "log_level.h"

template<typename GameType, typename RendererType, typename LoggerType>
class GameRunner {

private:
    GameType& game;
    RendererType& renderer;
    InputHandler& input;
    SaveManager& saveManager;
    LoggerType& logger;
    std::string saveFile;


    int readNumber(int minimum, int maximum) {
        int value = minimum;
        while (!input.readNumber(minimum, maximum, value)) {
            renderer.renderNumberError(minimum, maximum);
        }
        return value;
    }



    AbilityType abilityTypeFromChoice(int choice) const {
        if (choice == 1) return AbilityType::AreaAttack;
        if (choice == 2) return AbilityType::RangedAttack;
        if (choice == 3) return AbilityType::Heal;
        return AbilityType::Teleport;
    }

    ItemType itemTypeFromChoice(int choice) const {
        if (choice == 1) return ItemType::Health;
        if (choice == 2) return ItemType::Energy;
        return ItemType::Attack;
    }

    
    void logGameFeedback() {
        if (!game.getLastMessage().empty()) {
            logger.log(
                game.lastActionIsGameError() ? LogLevel::GameError : LogLevel::GameInfo,
                game.getLastMessage()
            );
        }
        for (const std::string& event : game.getRecentEvents()) {
            logger.log(LogLevel::GameInfo, event);
        }
    }

    void chooseInitialAbility() {
        while (game.getPlayer().getAbilityCount() == 0) {
            renderer.renderInitialAbilityMenu();
            int choice = readNumber(1, 4);
            game.addInitialAbility(abilityTypeFromChoice(choice));
            renderer.renderMessage(game.getLastMessage());
            logGameFeedback();
        }
    }

    void resolveRankChoices() {
        while (game.hasPendingRankChoice() && !game.isFinished()) {
            bool canChooseNew = game.canChooseNewAbility();
            bool canUpgrade = game.canUpgradeAbilities();
            renderer.renderRankMenu(canChooseNew, canUpgrade);

            if (!canChooseNew && !canUpgrade) {
                game.skipRankChoice();
                renderer.renderMessage(game.getLastMessage());
                logGameFeedback();
                continue;
            }

            int action = 0;
            if (canChooseNew && canUpgrade) {
                action = readNumber(1, 2);
            }
            else if (canChooseNew) {
                action = 1;
            }
            else {
                action = 2;
            }

            if (action == 1) {
                bool selected = false;
                while (!selected) {
                    renderer.renderInitialAbilityMenu();
                    int choice = readNumber(1, 4);
                    selected = game.chooseNewAbility(abilityTypeFromChoice(choice));
                    renderer.renderMessage(game.getLastMessage());
                    logGameFeedback();
                }
            }
            else {
                renderer.renderAbilities(game.getPlayer());
                int index = readNumber(1, game.getPlayer().getAbilityCount()) - 1;
                game.upgradeAbility(index);
                renderer.renderMessage(game.getLastMessage());
                logGameFeedback();
            }
        }
    }

    void handleAbility() {
        if (game.getPlayer().getAbilityCount() == 0) {
            renderer.renderMessage("No abilities available");
            logger.log(LogLevel::GameError, "Player tried to use an ability without abilities");
            return;
        }

        renderer.renderAbilities(game.getPlayer());
        int index = readNumber(1, game.getPlayer().getAbilityCount()) - 1;
        AbilityType type = game.getPlayerAbilityType(index);

        if (type == AbilityType::Heal) {
            game.useSelfAbility(index);
        }
        else if (type == AbilityType::AreaAttack) {
            game.useAreaAbility(index);
        }
        else {
            renderer.renderAbilityTargetPrompt(true);
            int x = 0;
            int y = 0;
            if (!input.readCoordinates(x, y)) {
                renderer.renderMessage("Invalid coordinates");
                logger.log(LogLevel::GameError, "Invalid coordinates were entered for ability");
                return;
            }

            if (type == AbilityType::RangedAttack) {
                game.useRobotTargetAbility(index, x, y);
            }
            else {
                game.useCellTargetAbility(index, x, y);
            }
        }

        renderer.renderMessage(game.getLastMessage());
        logGameFeedback();
    }

    void handleInventory() {
        renderer.renderInventory(game.getPlayer());
        renderer.renderItemMenu();
        int choice = readNumber(1, 3);
        game.useItem(itemTypeFromChoice(choice));
        renderer.renderMessage(game.getLastMessage());
        logGameFeedback();
    }

    void saveGame() {
        logger.log(LogLevel::ProgramInfo, "Attempting to save game to " + saveFile);
        GameSaveData data = game.createSaveData();
        if (saveManager.save(data, saveFile)) {
            renderer.renderMessage("Game saved");
            logger.log(LogLevel::ProgramInfo, "Game saved to " + saveFile);
        }
        else {
            renderer.renderMessage("Game could not be saved");
            logger.log(
                LogLevel::ProgramError,
                "Failed to save game to " + saveFile + ": " + saveManager.getLastError()
            );
        }
    }

    void loadGame() {
        logger.log(LogLevel::ProgramInfo, "Attempting to load game from " + saveFile);
        GameSaveData loaded;
        if (!saveManager.load(saveFile, loaded)) {
            renderer.renderMessage("Save file is missing or invalid. Current game was not changed.");
            logger.log(
                LogLevel::ProgramError,
                "Failed to load " + saveFile + ": " + saveManager.getLastError()
            );
            return;
        }

        if (!game.restoreFromSaveData(loaded)) {
            renderer.renderMessage("Save cannot be loaded into this game mode. Current game was not changed.");
            logger.log(LogLevel::ProgramError, game.getLastMessage());
            return;
        }

        renderer.renderMessage("Game loaded");
        logger.log(LogLevel::ProgramInfo, "Game loaded from " + saveFile);
        logGameFeedback();
    }

    void handleMovement(CommandType command) {
        int dx = 0;
        int dy = 0;
        if (command == CommandType::MoveUp) dy = -1;
        else if (command == CommandType::MoveDown) dy = 1;
        else if (command == CommandType::MoveLeft) dx = -1;
        else if (command == CommandType::MoveRight) dx = 1;

        game.movePlayer(dx, dy);
        renderer.renderMessage(game.getLastMessage());
        logGameFeedback();

        if (!game.isFinished() && game.getPlayer().getMovementPoints() <= 0) {
            game.finishPlayerTurn();
            logGameFeedback();
        }
    }

public:
    GameRunner(
        GameType& gameValue,
        RendererType& rendererValue,
        InputHandler& inputValue,
        SaveManager& saveManagerValue,
        LoggerType& loggerValue,
        const std::string& saveFileName = "save.txt"
    )
        : game(gameValue),
          renderer(rendererValue),
          input(inputValue),
          saveManager(saveManagerValue),
          logger(loggerValue),
          saveFile(saveFileName)
    {
    }

    void run() {
        if (!input.loadConfig("controls.cfg")) {
            renderer.renderMessage(
                "controls.cfg is invalid or missing. Default controls are used."
            );
            logger.log(
                LogLevel::ProgramError,
                "Invalid controls.cfg. Default controls were activated"
            );
        }

        if (!renderer.isConfigLoaded()) {
            renderer.renderMessage(
                "render.cfg is invalid or missing. Default visualization is used."
            );
            logger.log(
                LogLevel::ProgramError,
                "Invalid render.cfg. Default visualization was activated"
            );
        }

        chooseInitialAbility();
        renderer.renderDifficultyInfo(
            game.getDifficulty(),
            game.getDifficultyModifiers()
        );

        bool exitToMenu = false;
        while (!game.isFinished() && !exitToMenu) {
            resolveRankChoices();
            if (game.isFinished()) {
                break;
            }

            renderer.renderLevelInfo(game.getCurrentLevel(), game.getMode());
            renderer.render(game.getField(), game.getPlayer());
            renderer.renderStatus(game.getPlayer());
            renderer.renderHelp();

            CommandType command = input.readCommand();
            switch (command) {
                case CommandType::MoveUp:
                case CommandType::MoveDown:
                case CommandType::MoveLeft:
                case CommandType::MoveRight:
                    handleMovement(command);
                    break;
                case CommandType::UseAbility:
                    handleAbility();
                    break;
                case CommandType::UseInventory:
                    handleInventory();
                    break;
                case CommandType::NextRenderMode:
                    renderer.nextMode();
                    renderer.renderCurrentMode();
                    break;
                case CommandType::EndTurn:
                    game.finishPlayerTurn();
                    renderer.renderMessage(game.getLastMessage());
                    logGameFeedback();
                    break;
                case CommandType::Save:
                    saveGame();
                    break;
                case CommandType::Load:
                    loadGame();
                    break;
                case CommandType::ExitToMenu:
                    exitToMenu = true;
                    logger.log(LogLevel::ProgramInfo, "Player exited to main menu");
                    break;
                case CommandType::Invalid:
                    renderer.renderMessage("Unknown command");
                    logger.log(LogLevel::GameError, "Unknown command entered");
                    break;
            }
        }

        if (game.isFinished()) {
            renderer.renderResult(game.hasWon());
            logger.log(
                LogLevel::ProgramInfo,
                game.hasWon() ? "Game finished with victory" : "Game finished with defeat"
            );
        }
    }
};
