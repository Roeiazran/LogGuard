#ifndef LOGGUARD_CLI_HPP
#define LOGGUARD_CLI_HPP

#include <cstddef>
#include <string>

int runCli(int argc, char ** argv);

// Parses a positive integer threshold.
// Throws std::invalid_argument if text is not a positive integer or is out of range.
std::size_t parseThreshold(const std::string& text);


#endif // LOGGUARD_CLI_HPP
