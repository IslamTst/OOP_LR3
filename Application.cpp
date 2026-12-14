#include "Application.h"
#include <cstdlib>
#include <ctime>


Application::Application() {
    std::srand(static_cast<unsigned int>(std::time(nullptr)));
}

int Application::readChoice(int minimum, int maximum) {
    int value = minimum;
    while (!menuInput.readNumber(minimum, maximum, value)) {
        menuRenderer.renderNumberError(minimum, maximum);
    }
    return value;
}
bool Application::readYesNo() {
    bool value = false;
    while (!menuInput.readYesNo(value)) {
        menuRenderer.renderYesNoError();
    }
    return value;
}

std::array<bool, 4> Application::chooseLogLevels() {
    std::array<bool, 4> levels{};
    for (int i = 0; i < 4; ++i) {
        menuRenderer.renderLogLevelQuestion(static_cast<LogLevel>(i));
        levels[i] = readYesNo();
    }
    return levels;
}
int Application::chooseVisualization() {
    menuRenderer.renderVisualModeMenu();
    return readChoice(1, 2);
}

int Application::chooseLogFileMode() {
    menuRenderer.renderLogFileModeMenu();
    return readChoice(1, 2);
}

std::unique_ptr<LoggerBase> Application::createLogger(
    int mode, const std::array<bool, 4>& logLevels
) {
    if (mode == 1) {
        return std::make_unique<Logger<SingleFileOutput>>(logLevels);
    }
    return std::make_unique<Logger<SplitFileOutput>>(logLevels);
}

void Application::dispatchGame(GameMode mode, Difficulty difficulty, const GameSaveData* data) {
    int visualization = chooseVisualization();
    int logFileMode = chooseLogFileMode();
    std::array<bool, 4> logLevels = chooseLogLevels();
    std::unique_ptr<LoggerBase> logger = createLogger(logFileMode, logLevels);

    std::unique_ptr<Renderer> renderer;
    if (visualization == 1) {
        renderer = createRenderer<Renderer>(*logger);
    }
    else {
        renderer = createRenderer<ConfigurableRenderer>(*logger);
    }

    switch (mode) {
        case GameMode::Fixed:
            launchGame<Game<FixedLevelGenerator, 3>>(difficulty, data, *renderer, *logger);
            break;
        case GameMode::Random:
            launchGame<Game<RandomLevelGenerator, 3>>(difficulty, data, *renderer, *logger);
            break;
        case GameMode::Infinite:
            launchGame<Game<InfiniteLevelGenerator, 0>>(difficulty, data, *renderer, *logger);
            break;
    }
}

void Application::startNewGame() {
    menuRenderer.renderGameModeMenu();
    GameMode mode = static_cast<GameMode>(readChoice(1, 3));
    menuRenderer.renderDifficultyMenu();
    Difficulty difficulty = static_cast<Difficulty>(readChoice(1, 3));
    dispatchGame(mode, difficulty, nullptr);
}
void Application::loadGame() {
    GameSaveData data;
    if (!saveManager.load("save.txt", data)) {
        menuRenderer.renderMessage(
            "save.txt could not be loaded: " + saveManager.getLastError()
        );
        return;
    }
    dispatchGame(data.mode, data.difficulty, &data);
}
void Application::run() {
    bool running = true;
    while (running) {
        menuRenderer.renderMainMenu();
        int choice = readChoice(1, 3);
        if (choice == 1) {
            startNewGame();
        }
        else if (choice == 2) {
            loadGame();
        }
        else {
            running = false;
        }
    }
}
