#include "cli.hpp"
#include "check.hpp"

#include <cstdlib>
#include <stdexcept>
#include <string>


// Checks that parseThreshold rejects `text` with std::invalid_argument.
void expectRejected(const std::string& text, int& failures) {
    try {
        parseThreshold(text);
        check(false, "threshold '" + text + "' should be rejected", failures);
    } catch (const std::invalid_argument&) {
        // Expected.
    }
}

// Checks that parseThreshold accepts `text` and returns `expected`.
void expectAccepted(const std::string& text, std::size_t expected, int& failures) {
    try {
        check(parseThreshold(text) == expected,
              "threshold '" + text + "' should parse to " + std::to_string(expected), failures);
    } catch (const std::invalid_argument& e) {
        check(false, "threshold '" + text + "' should be accepted, got: " + e.what(), failures);
    }
}

void testValidThresholds(int& failures) {
    expectAccepted("1", 1, failures);
    expectAccepted("2", 2, failures);
    expectAccepted("3", 3, failures);
    expectAccepted("100", 100, failures);
}

void testNonPositiveThresholds(int& failures) {
    expectRejected("0", failures);
    expectRejected("00", failures);
    expectRejected("-1", failures);
}

void testNonNumericThresholds(int& failures) {
    expectRejected("abc", failures);
    expectRejected("", failures);
    expectRejected("+5", failures);
    expectRejected(" 5", failures);
}

void testPartialThresholds(int& failures) {
    // from_chars succeeds on the leading digits; only the ptr check rejects these.
    expectRejected("5x", failures);
    expectRejected("5 ", failures);
    expectRejected("3.5", failures);
}

void testOverflowThreshold(int& failures) {
    // Larger than any 64-bit std::size_t.
    expectRejected("99999999999999999999999", failures);
}

int main() {

    int failures = 0;
    testValidThresholds(failures);
    testNonPositiveThresholds(failures);
    testNonNumericThresholds(failures);
    testPartialThresholds(failures);
    testOverflowThreshold(failures);

    return failures > 0 ? EXIT_FAILURE : EXIT_SUCCESS;
}
