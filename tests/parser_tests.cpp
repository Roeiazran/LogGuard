#include "parser.hpp"
#include "check.hpp"


#include <iostream>
#include <cstdlib>


void testValidRecord(int& failures) {

    std::optional<LogRecord> r = parseLine("2026-11-29T10:30:00 INFO Server started");
    check(r.has_value(), "valid line parses", failures);
    if (r) {
        check(r->timestamp == "2026-11-29T10:30:00", "valid line: timestamp", failures);
        check(r->severity == Severity::Info, "valid line: severity", failures);
        check(r->message == "Server started", "valid line: message", failures);
    }
}

void testMultiWordMessage(int &failures) {
    std::optional<LogRecord> r = parseLine("ts WARN High CPU  usage on node 3   ");
    check(r.has_value(), "multi-word parses", failures);
    if (r) {
        check(r->message == "High CPU  usage on node 3", "multi-word: message", failures);
        check(r->severity == Severity::Warning, "multi-word: severity", failures);
    }
}

void testUnknownSeverity(int& failures) {
    check(!parseLine("ts DEBUG something").has_value(), "unknown severity: rejected", failures);
    check(!parseLine("ts info something").has_value(), "lowercase severity: rejected", failures);
}

void testBlankLine(int& failures) {
    check(!parseLine("").has_value(), "blank line: rejected", failures);
    check(!parseLine("   \t  ").has_value(), "whitespace-only line: rejected", failures);
}

void testMissingSeverity(int& failures) {
    check(!parseLine("ts").has_value(), "missing severity: rejected", failures);
}

void testMissingMessage(int& failures) {
    check(!parseLine("ts INFO").has_value(), "missing message: rejected", failures);
    check(!parseLine("ts INFO    ").has_value(), "whitespace-only message: rejected", failures);
}

void testRecordOwnsItsData(int& failures) {
    std::optional<LogRecord> r;
    {
        std::string line = "2026-11-29T10:30:01 ERROR Connection failed";
        r = parseLine(line);
        line = "overwritten";
    } // line is destroyed here; the record must not depend on it

    check(r.has_value(), "ownership: parses", failures);
    if (r) {
        check(r->timestamp == "2026-11-29T10:30:01", "ownership: timestamp", failures);
        check(r->severity == Severity::Error, "ownership: severity", failures);
        check(r->message == "Connection failed", "ownership: message", failures);
    }
}

void testTimestampIsNotValidated(int& failures) {
    // Arrange: the first token is not a date; §1 treats the timestamp as text.
    const std::string line = "not-a-date INFO Server started";

    // Act
    std::optional<LogRecord> r = parseLine(line);

    // Assert
    check(r.has_value(), "non-date timestamp: parses", failures);
    if (r) {
        check(r->timestamp == "not-a-date", "non-date timestamp: kept as text", failures);
    }
}

int main() {

    int failures = 0;
    testValidRecord(failures);
    testMultiWordMessage(failures);
    testUnknownSeverity(failures);
    testBlankLine(failures);
    testMissingSeverity(failures);
    testMissingMessage(failures);
    testRecordOwnsItsData(failures);
    testTimestampIsNotValidated(failures);

    return failures > 0 ? EXIT_FAILURE : EXIT_SUCCESS;
}