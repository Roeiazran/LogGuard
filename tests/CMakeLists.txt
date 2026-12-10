
add_executable(parser_tests
    parser_tests.cpp
)
target_link_libraries(parser_tests PRIVATE parser)
add_test(NAME ParserTest COMMAND parser_tests)

add_executable(analyzer_tests analyzer_tests.cpp)
target_link_libraries(analyzer_tests PRIVATE analyzer)
add_test(NAME AnalyzerTest COMMAND analyzer_tests)
