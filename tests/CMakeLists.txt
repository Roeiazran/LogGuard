
add_executable(parser_tests
    parser_tests.cpp
)

target_link_libraries(parser_tests PRIVATE parser)
add_test(NAME ParserTest COMMAND parser_tests)
