#pragma once

#include <map>
#include <string>
#include "command_type.h"

class InputHandler {
private:
    std::map<CommandType, char> keys;

    void setDefaultConfig();
    CommandType commandFromName(const std::string& name) const;
    char normalizedKey(char key) const;

public:
    InputHandler();

    bool loadConfig(const std::string& fileName);
    CommandType readCommand() const;
    bool readNumber(int minimum, int maximum, int& value) const;
    bool readCoordinates(int& x, int& y) const;
    bool readYesNo(bool& value) const;
};
