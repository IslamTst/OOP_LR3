#pragma once
#include <string>
#include <iosfwd>
#include "GameSaveData.h"

class SaveManager {
private:
    mutable std::string lastError;
    bool writeRobot(std::ostream& output, const GameSaveData::RobotData& robot) const;
    bool readRobot(std::istream& input, GameSaveData::RobotData& robot) const;
    static bool validateRobot(const GameSaveData::RobotData& robot, bool expectedEnemy);

public:
    static bool validate(const GameSaveData& data);
    static bool validateForGame(const GameSaveData& data, GameMode mode, int levelCount);
    bool save(const GameSaveData& data, const std::string& fileName) const;
    bool load(const std::string& fileName, GameSaveData& data) const;
    const std::string& getLastError() const;
};
