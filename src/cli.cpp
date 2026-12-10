#include "cli.hpp"
#include <string>
#include <optional>
#include <cstdlib>
#include <iostream>
#include <fstream>


#include "parser.hpp"
#include "analyzer.hpp"


namespace {
    bool countAndPrintLines(std::ifstream& file) {

        std::string line;
        Analyzer analyzer;

        while (std::getline(file, line)) {
            
            std::optional<LogRecord> optRecord = parseLine(line);
            analyzer.add(optRecord);

            if (!optRecord) continue;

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

        std::cout << "Total lines: " << analyzer.getTotal() << '\n'
            << "Valid: " << analyzer.getValid() << '\n'
            << "Malformed: " << analyzer.getMalformed() << '\n';

        return true;
    }
}


int runCli(int argc, char** argv) {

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