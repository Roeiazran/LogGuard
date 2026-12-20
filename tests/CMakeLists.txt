
add_executable(parser_tests
    parser_tests.cpp
)
target_link_libraries(parser_tests PRIVATE parser)
add_test(NAME ParserTest COMMAND parser_tests)

add_executable(analyzer_tests analyzer_tests.cpp)
target_link_libraries(analyzer_tests PRIVATE analyzer)
add_test(NAME AnalyzerTest COMMAND analyzer_tests)

add_executable(cli_tests cli_tests.cpp)
target_link_libraries(cli_tests PRIVATE cli)
add_test(NAME CliTest COMMAND cli_tests)

# Command-line checks: run the real logguard executable.
set(SAMPLE ${CMAKE_SOURCE_DIR}/sample.log)

# Rejected arguments: each must exit nonzero.
add_test(NAME CliThresholdZero COMMAND logguard ${SAMPLE} 0)
add_test(NAME CliThresholdNegative COMMAND logguard ${SAMPLE} -1)
add_test(NAME CliThresholdNonNumeric COMMAND logguard ${SAMPLE} abc)
add_test(NAME CliThresholdPartial COMMAND logguard ${SAMPLE} 5x)
add_test(NAME CliThresholdEmpty COMMAND logguard ${SAMPLE} "")
add_test(NAME CliThresholdOverflow COMMAND logguard ${SAMPLE} 99999999999999999999999)
add_test(NAME CliExtraArgument COMMAND logguard ${SAMPLE} 3 extra)
add_test(NAME CliNoArguments COMMAND logguard)
add_test(NAME CliMissingFile COMMAND logguard ${CMAKE_SOURCE_DIR}/missing.log)
set_tests_properties(
    CliThresholdZero CliThresholdNegative CliThresholdNonNumeric CliThresholdPartial
    CliThresholdEmpty CliThresholdOverflow CliExtraArgument CliNoArguments CliMissingFile
    PROPERTIES WILL_FAIL TRUE
)

# Accepted arguments: the alert line must show the threshold used.
add_test(NAME CliDefaultThreshold COMMAND logguard ${SAMPLE})
set_tests_properties(CliDefaultThreshold PROPERTIES
    PASS_REGULAR_EXPRESSION "Alert: yes \\(ERROR threshold: 2\\)")
add_test(NAME CliCustomThreshold COMMAND logguard ${SAMPLE} 3)
set_tests_properties(CliCustomThreshold PROPERTIES
    PASS_REGULAR_EXPRESSION "Alert: no \\(ERROR threshold: 3\\)")

# Exit code: no properties, so the test passes only on exit 0.
# sample.log raises an alert at the default threshold and has malformed lines;
# per §1 that is still a normal completion. (PASS_REGULAR_EXPRESSION above ignores
# the exit code, so those tests cannot check this.)
add_test(NAME CliAlertExitsZero COMMAND logguard ${SAMPLE})

# End-to-end: the full output on the committed sample must match the committed
# expected output, and the exit code must be 0.
add_test(NAME EndToEndSample
    COMMAND ${CMAKE_COMMAND}
        -DPROGRAM=$<TARGET_FILE:logguard>
        -DINPUT=${SAMPLE}
        -DEXPECTED=${CMAKE_CURRENT_SOURCE_DIR}/expected/sample.out
        -P ${CMAKE_CURRENT_SOURCE_DIR}/compare_output.cmake
)
