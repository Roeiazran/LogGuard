#ifndef LOGGUARD_ANALYZER_HPP
#define LOGGUARD_ANALYZER_HPP


#include "parser.hpp"
#include <optional>
#include <cstddef>


class Analyzer {
private:
    std::size_t _valid = 0;
    std::size_t _malformed = 0;

public:

    std::size_t getValid() const {
        return _valid;
    }

    std::size_t getMalformed() const {
        return _malformed;
    }

    std::size_t getTotal() const {
        return _valid + _malformed;
    }

    void add(const std::optional<LogRecord>& record);
};


#endif // LOGGUARD_ANALYZER_HPP
