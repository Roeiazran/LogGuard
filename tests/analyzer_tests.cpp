#include "analyzer.hpp"
#include "check.hpp"

#include <cstddef>
#include <cstdlib>
#include <optional>
#include <string>


// Adds `count` valid records of the given severity.
void addRecords(Analyzer& analyzer, Severity severity, std::size_t count) {
    for (std::size_t i = 0; i < count; ++i) {
        analyzer.add(LogRecord{"ts", severity, "msg"});
    }
}

// Adds `count` malformed results.
void addMalformed(Analyzer& analyzer, std::size_t count) {
    for (std::size_t i = 0; i < count; ++i) {
        analyzer.add(std::nullopt);
    }
}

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

void testSeverityCounts(int& failures) {
    Analyzer analyzer;
    // A different count per severity, so that swapped buckets can't pass.
    addRecords(analyzer, Severity::Info, 1);
    addMalformed(analyzer, 1);
    addRecords(analyzer, Severity::Warning, 2);
    addRecords(analyzer, Severity::Error, 3);
    addMalformed(analyzer, 1);

    check(analyzer.getCount(Severity::Info) == 1, "severity counts: INFO", failures);
    check(analyzer.getCount(Severity::Warning) == 2, "severity counts: WARN", failures);
    check(analyzer.getCount(Severity::Error) == 3, "severity counts: ERROR", failures);
    check(analyzer.getValid() == 6, "severity counts: valid", failures);
    check(analyzer.getMalformed() == 2, "severity counts: malformed", failures);
    check(analyzer.getTotal() == 8, "severity counts: total", failures);
}

void testAlertBoundaries(int& failures) {
    // Default threshold is 2: the alert is raised when ERROR reaches it.
    const bool expected[] = {false, false, true, true};

    for (std::size_t errors = 0; errors < 4; ++errors) {
        Analyzer analyzer;
        addRecords(analyzer, Severity::Error, errors);

        check(analyzer.hasAlert() == expected[errors],
              "alert boundaries: " + std::to_string(errors) + " ERROR", failures);
    }
}

void testNoAlertWithoutErrors(int& failures) {
    Analyzer analyzer;
    addRecords(analyzer, Severity::Info, 5);
    addRecords(analyzer, Severity::Warning, 5);
    addMalformed(analyzer, 5);

    check(!analyzer.hasAlert(), "no ERROR records: no alert", failures);
}

void testCustomThreshold(int& failures) {
    Analyzer analyzer{5};
    check(analyzer.getErrorThreshold() == 5, "custom threshold: value", failures);

    addRecords(analyzer, Severity::Error, 4);
    check(!analyzer.hasAlert(), "custom threshold: 4 ERROR, no alert", failures);

    addRecords(analyzer, Severity::Error, 1);
    check(analyzer.hasAlert(), "custom threshold: 5 ERROR, alert", failures);
}

int main() {

    int failures = 0;
    testNewAnalyzer(failures);
    testOneValid(failures);
    testOneMalformed(failures);
    testMixed(failures);
    testSeverityCounts(failures);
    testAlertBoundaries(failures);
    testNoAlertWithoutErrors(failures);
    testCustomThreshold(failures);

    return failures > 0 ? EXIT_FAILURE : EXIT_SUCCESS;
}
