#include "cli.hpp"
#include <string>
#include <cstdlib>
#include <iostream>
#include <fstream>
#include <initializer_list>


#include "parser.hpp"
#include "analyzer.hpp"


namespace {
    bool analyzeFile(std::ifstream& file) {

        std::string line;
        Analyzer analyzer;

        while (std::getline(file, line)) {
            analyzer.add(parseLine(line));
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
            
        for (Severity s : {Severity::Info, Severity::Warning, Severity::Error }) {
            std::cout << valueBySeverity(s) << ": " << analyzer.getCount(s) << '\n';
        }
        
        std::cout << "Alert: " << (analyzer.hasAlert() ? "yes" : "no") 
            << " (ERROR threshold: " << analyzer.getErrorThreshold() << ')' << '\n';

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

    bool readSuccess = analyzeFile(file);

    if (!readSuccess) {
        std::cerr << "Failed to read file: " << path << '\n';
        return EXIT_FAILURE;
    }
 
    return EXIT_SUCCESS;
}