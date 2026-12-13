#pragma once

#include <array>
#include "renderer.h"
#include "ConfigurableRenderer.h"
#include "input_handler.h"
#include "SaveManager.h"
#include "Logger.h"
#include "GameRunner.h"
#include "game.h"
#include "FixedLevelGenerator.h"
#include "RandomLevelGenerator.h"
#include "InfiniteLevelGenerator.h"

class Application {
private:
    Renderer menuRenderer;
    InputHandler menuInput;
    SaveManager saveManager;

    int readChoice(int minimum, int maximum);
    bool readYesNo();
    std::array<bool, 4> chooseLogLevels();
    int chooseVisualization();
    int chooseLogFileMode();

    template<typename GameType, typename RendererType, bool SeparateFiles>
    void launchGame(Difficulty difficulty, const GameSaveData* data,
                    const std::array<bool, 4>& logLevels) {
        RendererType renderer;
        InputHandler input;
        Logger<SeparateFiles> logger(
            logLevels[0], logLevels[1], logLevels[2], logLevels[3]
        );
        GameType game;
        bool started;
        if (data == nullptr) {
            logger.log(LogLevel::ProgramInfo, "Attempting to start a new game");
            started = game.startNewGame(difficulty);
        }
        else {
            logger.log(LogLevel::ProgramInfo, "Attempting to restore game state");
            started = game.restoreFromSaveData(*data);
        }

        if (!started) {
            std::string message = "New game could not be started. Check level files.";
            if (data != nullptr) {
                message = "Save is not compatible with selected game type.";
            }
            renderer.renderMessage(message);
            logger.log(LogLevel::ProgramError, message);
            return;
        }

        if (data == nullptr) {
            logger.log(LogLevel::ProgramInfo, "New game started");
        }
        else {
            logger.log(LogLevel::ProgramInfo, "Game loaded from save.txt");
        }
        GameRunner<GameType, RendererType, Logger<SeparateFiles>> runner(
            game, renderer, input, saveManager, logger
        );
        runner.run();
    }

    template<typename GameType>
    void dispatchGame(Difficulty difficulty, const GameSaveData* data,
                      int visualization, int logFileMode,
                      const std::array<bool, 4>& logLevels) {
        if (visualization == 1 && logFileMode == 1) {
            launchGame<GameType, Renderer, false>(difficulty, data, logLevels);
        }
        else if (visualization == 1 && logFileMode == 2) {
            launchGame<GameType, Renderer, true>(difficulty, data, logLevels);
        }
        else if (visualization == 2 && logFileMode == 1) {
            launchGame<GameType, ConfigurableRenderer, false>(difficulty, data, logLevels);
        }
        else {
            launchGame<GameType, ConfigurableRenderer, true>(difficulty, data, logLevels);
        }
    }

    void startNewGame();
    void loadGame();

public:
    Application();
    void run();
};
