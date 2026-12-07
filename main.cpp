#include <iostream>
#include <cstdlib>
#include <fstream>
#include <string>

#include "parser.hpp"

bool countAndPrintLines(std::ifstream& file) {

    std::string line;
    std::size_t validCount = 0;
    std::size_t malformedCount = 0;
    std::size_t totalCount = 0;

    while (std::getline(file, line)) {
        totalCount++;
        std::optional<LogRecord> optRecord = parseLine(line);

        if (!optRecord) {
            malformedCount++;
            continue;
        }

        validCount++;
        
        const LogRecord& record = optRecord.value();

        std::cout << "Timestamp: " << record.timestamp 
            << ", Severity: " << valueBySeverity(record.severity)
            << ", Message: " << record.message << '\n';
    }

    // Normal completion ends with eofbit set; anything else is a read failure.
    // Directory paths: on macOS (libc++), opening a directory succeeds and the
    // first read reports end-of-file, so a directory is treated as an empty
    // file ("Total lines: 0", exit 0). This was tested and is a known limitation.
    if (!file.eof() || file.bad()) {
        return false;
    }

    std::cout << "Total lines: " << totalCount << '\n'
        << "Valid: " << validCount << '\n'
        << "Malformed: " << malformedCount << '\n';

    return true;
}


int main(int argc, char** argv) {

    if (argc != 2) {
        std::cerr << "Invalid arguments" << '\n';
        std::cerr << "Usage: logguard <log-file>" << '\n';
        return EXIT_FAILURE;
    }

    std::string path = argv[1]; 
    std::ifstream file (path);

    if (!file.is_open()) {
        std::cerr << "Error: cannot open file " << path << '\n';
        return EXIT_FAILURE;
    }

    bool readSuccess = countAndPrintLines(file);

    if (!readSuccess) {
        std::cerr << "Failed to read file: " << path << '\n';
        return EXIT_FAILURE;
    }
 
    return EXIT_SUCCESS;
}