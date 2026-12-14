#pragma once
#include <array>
#include <string>
#include "log_level.h"
#include "LogOutput.h"
#include "EventText.h"

class LoggerBase {
private:
    std::array<bool, 4> enabled;
    static const char* levelName(LogLevel level);
protected:
    virtual bool write(LogLevel level, const std::string& message) const = 0;
public:
    explicit LoggerBase(const std::array<bool, 4>& levels);
    virtual ~LoggerBase() = default;
    bool isEnabled(LogLevel level) const;
    void setEnabled(LogLevel level, bool value);
    bool log(LogLevel level, const std::string& message) const;
    bool log(LogLevel level, ActionResult result) const;
    bool log(const GameEvent& event) const;
};

template<typename Output>
class Logger : public LoggerBase {
private:
    Output output;
protected:
    bool write(LogLevel level, const std::string& message) const override {
        return output.write(level, message);
    }
public:
    explicit Logger(const std::array<bool, 4>& levels, const Output& destination = Output())
        : LoggerBase(levels), output(destination) {}
};
