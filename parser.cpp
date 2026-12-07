#include "parser.hpp"

#include <optional>
#include <sstream>

namespace {
    std::optional<Severity> severityByValue(const std::string& value) {

        if (value == "INFO") return Severity::Info;
        else if (value == "WARN") return Severity::Warning;
        else if (value == "ERROR") return Severity::Error;

        return std::nullopt;
    }

    void removeTrailingWhiteSpaces(std::string& str) {
        size_t lastIndex = str.find_last_not_of(" \t\r\n");
        str.resize(lastIndex + 1);
    }
}

std::string valueBySeverity(const Severity severity) {
    
    switch (severity)
    {
    case Severity::Info:
        return "INFO";
    case Severity::Warning:
        return "WARN";
    case Severity::Error:
        return "ERROR";
    }

    return "";
}

std::optional<LogRecord> parseLine(const std::string& line) {
    std::istringstream stream(line);
    std::string severityStr;
    std::string timestamp;
    std::string message;

    stream >> timestamp;
    stream >> severityStr;
    std::getline(stream >> std::ws, message);

    if (message.empty()) {
        return std::nullopt;
    }

    removeTrailingWhiteSpaces(message);

    std::optional<Severity> severity = severityByValue(severityStr);

    if (!severity) {
        return std::nullopt;
    }

    return LogRecord{timestamp, severity.value(), message};
}