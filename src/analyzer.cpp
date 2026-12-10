#include "analyzer.hpp"

void Analyzer::add(const std::optional<LogRecord>& record) {

    if (!record) {
        _malformed++;
    } else {
        _valid++;
    }
}