# End-to-end check: runs the program and compares its standard output with an
# expected-output file. Fails (nonzero exit) on a different output or exit code.
#
# Usage: cmake -DPROGRAM=<exe> -DINPUT=<log file> -DEXPECTED=<file> -P compare_output.cmake

foreach(var PROGRAM INPUT EXPECTED)
    if(NOT DEFINED ${var})
        message(FATAL_ERROR "compare_output.cmake: ${var} is not set")
    endif()
endforeach()

execute_process(
    COMMAND "${PROGRAM}" "${INPUT}"
    OUTPUT_VARIABLE actual
    ERROR_VARIABLE errors
    RESULT_VARIABLE exit_code
)

if(NOT exit_code EQUAL 0)
    message(FATAL_ERROR "Expected exit code 0, got ${exit_code}\nstderr:\n${errors}")
endif()

file(READ "${EXPECTED}" expected)

if(NOT actual STREQUAL expected)
    message(FATAL_ERROR "Output differs from ${EXPECTED}\n"
                        "--- expected ---\n${expected}"
                        "--- actual ---\n${actual}")
endif()
