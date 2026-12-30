if(NOT DEFINED BACKEND_EXECUTABLE OR NOT EXISTS "${BACKEND_EXECUTABLE}")
    message(FATAL_ERROR "Backend executable was not found: ${BACKEND_EXECUTABLE}")
endif()

execute_process(
    COMMAND "${BACKEND_EXECUTABLE}"
    INPUT_FILE "${CMAKE_CURRENT_LIST_DIR}/backend_smoke_input.txt"
    OUTPUT_VARIABLE backend_output
    ERROR_VARIABLE backend_error
    RESULT_VARIABLE backend_result
    TIMEOUT 3
)

if(NOT "${backend_result}" STREQUAL "0")
    message(FATAL_ERROR
        "Backend did not exit successfully (result=${backend_result}).\n"
        "stdout:\n${backend_output}\n"
        "stderr:\n${backend_error}")
endif()

if(NOT backend_output MATCHES "CPU")
    message(FATAL_ERROR "Backend output did not contain its startup/exit marker.")
endif()
