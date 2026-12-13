#pragma once

#include <string>
#include <iosfwd>
#include "GameSaveData.h"

class SaveManager {
private:
    mutable std::string lastError;
    bool writeRobot(std::ostream& output, const GameSaveData::RobotData& robot) const;
    bool readRobot(std::istream& input, GameSaveData::RobotData& robot) const;
    bool validateRobot(const GameSaveData::RobotData& robot, bool expectedEnemy) const;
    bool validate(const GameSaveData& data) const;

public:
    bool save(const GameSaveData& data, const std::string& fileName) const;
    bool load(const std::string& fileName, GameSaveData& data) const;
    const std::string& getLastError() const;
};
