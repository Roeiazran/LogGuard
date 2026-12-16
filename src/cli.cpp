#include "cli.hpp"
#include <string>
#include <cstdlib>
#include <iostream>
#include <fstream>
#include <initializer_list>
#include <stdexcept>
#include <charconv>

#include "parser.hpp"
#include "analyzer.hpp"


namespace {
    bool analyzeFile(std::ifstream& file, std::size_t threshold) {

        std::string line;
        Analyzer analyzer{threshold};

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


std::size_t parseThreshold(const std::string& text) {

    std::size_t value = 0;

    auto [ptr, ec] = std::from_chars(
        text.data(),
        text.data() + text.size(),
        value
    );

    if (ec == std::errc::result_out_of_range) {

        throw std::invalid_argument("Invalid threshold: '"  + text  + "', out of range.");
    } else if (ec == std::errc::invalid_argument) {

        throw std::invalid_argument("Invalid threshold: '"  + text + "', must be a positive integer.");
    } else if (value == 0) {

        throw std::invalid_argument("Invalid threshold: '"  + text + "', non-Positive threshold.");
    } else if (ptr != text.data() + text.size()) {

        throw std::invalid_argument("Invalid threshold: '"  + text  + "', unexpected characters after the number.");
    }

    return value;
}


int runCli(int argc, char** argv) {


    if (argc < 2 || argc > 3) {
        std::cerr << "Invalid arguments" << '\n';
        std::cerr << "Usage: logguard <log-file> [threshold]" << '\n';
        return EXIT_FAILURE;
    }

    std::size_t threshold = 2;
    if (argc == 3) {

        try {
            threshold = parseThreshold(argv[2]);
        } catch (const std::invalid_argument& e) {

            std::cerr << "Error: " << e.what() << '\n';
            return EXIT_FAILURE;
        }
    }
    

    std::string path = argv[1]; 
    std::ifstream file (path);

    if (!file.is_open()) {
        std::cerr << "Error: cannot open file " << path << '\n';
        return EXIT_FAILURE;
    }

    bool readSuccess = analyzeFile(file, threshold);

    if (!readSuccess) {
        std::cerr << "Failed to read file: " << path << '\n';
        return EXIT_FAILURE;
    }
 
    return EXIT_SUCCESS;
}