# Tests added with this function will be run as part of the build process.
# In case of performance (or other kind of) tests use the "add_test" built-in function.
function(arrakis_add_test_and_run_if_enabled NAME)
    add_test(NAME "${NAME}" COMMAND "${NAME}")
    if (ARRAKIS_RunUnitTestsToo)
        add_custom_command(
            TARGET "${NAME}"
            POST_BUILD
            COMMAND ${CMAKE_CTEST_COMMAND} -C $<CONFIGURATION> -R "${NAME}" --output-on-failures
            ) 
    endif()
endfunction(arrakis_add_test_and_run_if_enabled)


function(message)
    if (NOT ARRAKIS_MESSAGE_QUIET)
        _message(${ARGN})
    endif()
endfunction()