#include "LogOutput.h"
#include <fstream>

namespace {
void clearFile(const std::string& path) {
    std::ofstream output(path, std::ios::trunc);
}
bool appendLine(const std::string& path, const std::string& message) {
    std::ofstream output(path, std::ios::app);
    if (!output) return false;
    output << message << '\n';
    return static_cast<bool>(output);
}
}

SingleFileOutput::SingleFileOutput(const std::string& path) : fileName(path) {
    clearFile(fileName);
}
bool SingleFileOutput::write(LogLevel, const std::string& message) const {
    return appendLine(fileName, message);
}
SplitFileOutput::SplitFileOutput(const std::string& info, const std::string& errors)
    : infoFile(info), errorFile(errors) {
    clearFile(infoFile);
    clearFile(errorFile);
}
bool SplitFileOutput::write(LogLevel level, const std::string& message) const {
    bool error = level == LogLevel::ProgramError || level == LogLevel::GameError;
    return appendLine(error ? errorFile : infoFile, message);
}
