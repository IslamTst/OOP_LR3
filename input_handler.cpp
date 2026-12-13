#include "input_handler.h"
#include <cctype>
#include <fstream>
#include <iostream>
#include <limits>
#include <set>

namespace {
    struct Control {
        CommandType command;
        const char* name;
        char key;
    };

    const Control defaultControls[] = {
        {CommandType::MoveUp, "MoveUp", 'w'},
        {CommandType::MoveDown, "MoveDown", 's'},
        {CommandType::MoveLeft, "MoveLeft", 'a'},
        {CommandType::MoveRight, "MoveRight", 'd'},
        {CommandType::UseAbility, "UseAbility", 'u'},
        {CommandType::UseInventory, "UseInventory", 'i'},
        {CommandType::NextRenderMode, "NextRenderMode", 'm'},
        {CommandType::EndTurn, "EndTurn", 'e'},
        {CommandType::Save, "Save", 'v'},
        {CommandType::Load, "Load", 'l'},
        {CommandType::ExitToMenu, "ExitToMenu", 'q'}
    };
}

InputHandler::InputHandler() {
    setDefaultConfig();
}

char InputHandler::normalizedKey(char key) const {
    return static_cast<char>(std::tolower(static_cast<unsigned char>(key)));
}

void InputHandler::setDefaultConfig() {
    keys.clear();
    for (const Control& control : defaultControls) {
        keys[control.command] = control.key;
    }
}

CommandType InputHandler::commandFromName(const std::string& name) const {
    for (const Control& control : defaultControls) {
        if (name == control.name) {
            return control.command;
        }
    }
    return CommandType::Invalid;
}

bool InputHandler::loadConfig(const std::string& fileName) {
    setDefaultConfig();
    std::ifstream input(fileName);
    if (!input) {
        return false;
    }

    std::map<CommandType, char> loaded;
    std::set<char> usedKeys;
    std::string line;

    while (std::getline(input, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        if (line.empty()) {
            continue;
        }

        std::size_t separator = line.find('=');
        if (separator == std::string::npos || separator == 0 || separator + 1 >= line.size()) {
            return false;
        }

        std::string name = line.substr(0, separator);
        std::string keyText = line.substr(separator + 1);
        if (keyText.size() != 1 ||
            !std::isgraph(static_cast<unsigned char>(keyText[0]))) {
            return false;
        }

        CommandType command = commandFromName(name);
        char key = normalizedKey(keyText[0]);
        if (command == CommandType::Invalid || loaded.count(command) != 0 ||
            usedKeys.count(key) != 0) {
            return false;
        }

        loaded[command] = key;
        usedKeys.insert(key);
    }

    if (input.bad() || loaded.size() != keys.size()) {
        return false;
    }

    keys = loaded;
    return true;
}

CommandType InputHandler::readCommand() const {
    char key;
    if (!(std::cin >> key)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return CommandType::Invalid;
    }

    key = normalizedKey(key);
    for (const auto& pair : keys) {
        if (pair.second == key) {
            return pair.first;
        }
    }

    return CommandType::Invalid;
}

bool InputHandler::readNumber(int minimum, int maximum, int& value) const {
    if (!(std::cin >> value)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return false;
    }

    return value >= minimum && value <= maximum;
}

bool InputHandler::readCoordinates(int& x, int& y) const {
    if (std::cin >> x >> y) {
        return true;
    }

    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    return false;
}

bool InputHandler::readYesNo(bool& value) const {
    char answer;
    if (!(std::cin >> answer)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return false;
    }

    answer = normalizedKey(answer);
    if (answer == 'y') {
        value = true;
        return true;
    }
    if (answer == 'n') {
        value = false;
        return true;
    }
    return false;
}
