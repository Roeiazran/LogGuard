#include "analyzer.hpp"
#include "check.hpp"

#include <cstdlib>
#include <optional>


void testNewAnalyzer(int& failures) {
    Analyzer analyzer;

    check(analyzer.getValid() == 0, "new analyzer: valid", failures);
    check(analyzer.getMalformed() == 0, "new analyzer: malformed", failures);
    check(analyzer.getTotal() == 0, "new analyzer: total", failures);
}

void testOneValid(int& failures) {
    Analyzer analyzer;
    analyzer.add(LogRecord{"ts", Severity::Info, "msg"});

    check(analyzer.getValid() == 1, "one valid: valid", failures);
    check(analyzer.getMalformed() == 0, "one valid: malformed", failures);
    check(analyzer.getTotal() == 1, "one valid: total", failures);
}

void testOneMalformed(int& failures) {
    Analyzer analyzer;
    analyzer.add(std::nullopt);

    check(analyzer.getValid() == 0, "one malformed: valid", failures);
    check(analyzer.getMalformed() == 1, "one malformed: malformed", failures);
    check(analyzer.getTotal() == 1, "one malformed: total", failures);
}

void testMixed(int& failures) {
    Analyzer analyzer;
    analyzer.add(LogRecord{"ts", Severity::Info, "msg"});
    analyzer.add(std::nullopt);
    analyzer.add(LogRecord{"ts", Severity::Warning, "msg"});
    analyzer.add(std::nullopt);
    analyzer.add(LogRecord{"ts", Severity::Error, "msg"});

    // Different counts, so that swapped counters can't pass.
    check(analyzer.getValid() == 3, "mixed: valid", failures);
    check(analyzer.getMalformed() == 2, "mixed: malformed", failures);
    check(analyzer.getTotal() == 5, "mixed: total", failures);
}

int main() {

    int failures = 0;
    testNewAnalyzer(failures);
    testOneValid(failures);
    testOneMalformed(failures);
    testMixed(failures);

    return failures > 0 ? EXIT_FAILURE : EXIT_SUCCESS;
}
