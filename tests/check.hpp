#ifndef LOGGUARD_CHECK_HPP
#define LOGGUARD_CHECK_HPP

#include <string>
#include <iostream>


inline void check(bool condition, const std::string& description, int& failures) {
    if (!condition) {
        std::cerr << "FAIL: " << description << '\n';
        ++failures;
    }
}


#endif // LOGGUARD_CHECK_HPP