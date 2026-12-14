#ifndef LOGGUARD_ANALYZER_HPP
#define LOGGUARD_ANALYZER_HPP


#include "parser.hpp"
#include <optional>
#include <array>
#include <cstddef>


class Analyzer {
private:
    std::size_t _malformed = 0;
    std::array<std::size_t, 3> _count{};
    std::size_t _errorThreshold;

public:

    explicit Analyzer(std::size_t errorThreshold = 2) : _errorThreshold{errorThreshold} {}

    bool hasAlert() const {
        return getCount(Severity::Error) >= _errorThreshold;
    }

    std::size_t getErrorThreshold() const {
        return _errorThreshold;
    }

    std::size_t getMalformed() const {
        return _malformed;
    }

    std::size_t getTotal() const {
        return getValid() + _malformed;
    }

    std::size_t getValid() const {
        std::size_t valid = 0;
        
        for (size_t i = 0; i < _count.size(); i++) {
            valid += _count[i];
        }
        return valid;
    }

    void add(const std::optional<LogRecord>& record);

    std::size_t getCount(Severity severity) const;
};


#endif // LOGGUARD_ANALYZER_HPP
