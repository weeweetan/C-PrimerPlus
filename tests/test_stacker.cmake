function(run_stacker input)
    set(input_file "${CMAKE_CURRENT_BINARY_DIR}/stacker-input.txt")
    file(WRITE "${input_file}" "${input}")
    execute_process(
        COMMAND "${STACKER}"
        INPUT_FILE "${input_file}"
        RESULT_VARIABLE result
        OUTPUT_VARIABLE output
        ERROR_VARIABLE errors
        TIMEOUT 4)
    if(NOT result STREQUAL "0" OR NOT errors STREQUAL "")
        message(FATAL_ERROR "stacker returned ${result}\n${output}\n${errors}")
    endif()
    if(NOT output MATCHES "Bye\n$")
        message(FATAL_ERROR "stacker did not finish the command loop\n${output}")
    endif()
    set(stacker_output "${output}" PARENT_SCOPE)
endfunction()

# EOF in a command line or at the order prompt must end the demo.
run_stacker("A")
run_stacker("A\n")

run_stacker("a\n 2 \t\nA\n7\np\nP")
string(REGEX MATCHALL "PO #[0-9]+ popped" orders "${stacker_output}")
if(NOT orders STREQUAL "PO #7 popped;PO #2 popped")
    message(FATAL_ERROR "Expected both orders in last-in-first-out order\n${stacker_output}")
endif()

run_stacker("A\n12junk\nA\n-1\nA\n\nA\n9999999999999999999999999999999999999999\nA\n5\nP\nP\nq\n")
string(REGEX MATCHALL "Invalid PO number[.]" invalid_orders "${stacker_output}")
list(LENGTH invalid_orders invalid_count)
string(REGEX MATCHALL "PO #[0-9]+ popped" orders "${stacker_output}")
if(NOT invalid_count EQUAL 4 OR NOT orders STREQUAL "PO #5 popped"
   OR NOT stacker_output MATCHES "stack already empty")
    message(FATAL_ERROR "Expected to reject four invalid orders and process the valid order\n${stacker_output}")
endif()
