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

void Application::startNewGame() {
    menuRenderer.renderGameModeMenu();
    int mode = readChoice(1, 3);

    menuRenderer.renderDifficultyMenu();
    Difficulty difficulty = static_cast<Difficulty>(readChoice(1, 3));

    int visualization = chooseVisualization();
    int logFileMode = chooseLogFileMode();
    std::array<bool, 4> logLevels = chooseLogLevels();

    if (mode == static_cast<int>(GameMode::Fixed)) {
        dispatchGame<Game<FixedLevelGenerator, 3>>(
            difficulty, nullptr, visualization, logFileMode, logLevels
        );
    }
    else if (mode == static_cast<int>(GameMode::Random)) {
        dispatchGame<Game<RandomLevelGenerator, 3>>(
            difficulty, nullptr, visualization, logFileMode, logLevels
        );
    }
    else {
        dispatchGame<Game<InfiniteLevelGenerator, 0>>(
            difficulty, nullptr, visualization, logFileMode, logLevels
        );
    }
}

void Application::loadGame() {
    GameSaveData data;
    if (!saveManager.load("save.txt", data)) {
        menuRenderer.renderMessage(
            "save.txt could not be loaded: " + saveManager.getLastError()
        );
        return;
    }

    int visualization = chooseVisualization();
    int logFileMode = chooseLogFileMode();
    std::array<bool, 4> logLevels = chooseLogLevels();

    if (data.mode == GameMode::Fixed) {
        dispatchGame<Game<FixedLevelGenerator, 3>>(
            data.difficulty, &data, visualization, logFileMode, logLevels
        );
    }
    else if (data.mode == GameMode::Random) {
        dispatchGame<Game<RandomLevelGenerator, 3>>(
            data.difficulty, &data, visualization, logFileMode, logLevels
        );
    }
    else {
        dispatchGame<Game<InfiniteLevelGenerator, 0>>(
            data.difficulty, &data, visualization, logFileMode, logLevels
        );
    }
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
