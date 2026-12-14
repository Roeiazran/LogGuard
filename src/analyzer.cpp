#include "analyzer.hpp"

std::size_t Analyzer::getCount(Severity severity) const {
    return _count[static_cast<std::size_t>(severity)];
}

void Analyzer::add(const std::optional<LogRecord>& record) {

    if (!record) {
        _malformed++;
    } else {
        _count[static_cast<std::size_t>(record->severity)]++;
    }
}