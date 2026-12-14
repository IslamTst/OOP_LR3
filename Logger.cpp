#include "Logger.h"

LoggerBase::LoggerBase(const std::array<bool, 4>& levels) : enabled(levels) {}
const char* LoggerBase::levelName(LogLevel level) {
    switch (level) {
        case LogLevel::ProgramInfo: return "PROGRAM_INFO";
        case LogLevel::GameInfo: return "GAME_INFO";
        case LogLevel::ProgramError: return "PROGRAM_ERROR";
        case LogLevel::GameError: return "GAME_ERROR";
    }
    return "UNKNOWN";
}
bool LoggerBase::isEnabled(LogLevel level) const {
    return enabled[static_cast<int>(level)];
}
void LoggerBase::setEnabled(LogLevel level, bool value) {
    enabled[static_cast<int>(level)] = value;
}
bool LoggerBase::log(LogLevel level, const std::string& message) const {
    if (!isEnabled(level)) return true;
    return write(level, std::string("[") + levelName(level) + "] " + message);
}
bool LoggerBase::log(LogLevel level, ActionResult result) const {
    return log(level, actionText(result));
}
bool LoggerBase::log(const GameEvent& event) const {
    LogLevel level = event.type == EventType::NextLevelFailed
        ? LogLevel::GameError : LogLevel::GameInfo;
    return log(level, eventText(event));
}
