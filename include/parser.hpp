#ifndef LOGGUARD_PARSER_HPP
#define LOGGUARD_PARSER_HPP

#include <string>
#include <optional>

enum class Severity {
    Info,
    Warning,
    Error,
};

struct LogRecord {
    std::string timestamp;
    Severity severity;
    std::string message;
};


std::optional<LogRecord> parseLine(const std::string& line);
std::string valueBySeverity(const Severity severity);

#endif // LOGGUARD_PARSER_HPP
