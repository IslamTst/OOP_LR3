#pragma once
#include <array>
#include <memory>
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

    template<typename GameType>
    void launchGame(Difficulty difficulty, const GameSaveData* data,
                    Renderer& renderer, LoggerBase& logger) {
        InputHandler input;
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
        GameRunner<GameType> runner(
            game, renderer, input, saveManager, logger
        );
        runner.run();
    }

    std::unique_ptr<LoggerBase> createLogger(int mode, const std::array<bool, 4>& logLevels);

    // The template argument selects the renderer. The returned interface is
    // independent of the selected game and logger types.
    template<typename RendererType>
    std::unique_ptr<Renderer> createRenderer(LoggerBase& logger) {
        auto renderer = std::make_unique<RendererType>();
        if (!renderer->isConfigLoaded()) {
            renderer->renderMessage(
                "render.cfg is invalid or missing. Default visualization is used."
            );
            logger.log(LogLevel::ProgramError,
                       "Invalid render.cfg. Default visualization was activated");
        }
        return renderer;
    }

    void dispatchGame(GameMode mode, Difficulty difficulty, const GameSaveData* data);

    void startNewGame();
    void loadGame();

public:
    Application();
    void run();
};
