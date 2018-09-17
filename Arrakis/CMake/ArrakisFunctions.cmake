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
    if (NOT ARRAKIS_MESSAGE_QUIET OR ARRAKIS_CMAKE_DEBUG)
        _message(${ARGN})
    endif()
endfunction()

###
###

function(arrakis_include_user_cmake_file)
    get_filename_component(PARENT_DIR "${CMAKE_BINARY_DIR}" NAME_WE)
    include("../.vscode/${PARENT_DIR}.cmake"
        OPTIONAL
        RESULT_VARIABLE ARRAKIS_HAS_USER_FILE_LOADED)
    if (ARRAKIS_HAS_USER_FILE_LOADED)
        message(STATUS "Found user file in .vscode directory and loaded: .vscode/${PARENT_DIR}.cmake")
    else()
        message(STATUS "You can create '.vscode/${PARENT_DIR}.cmake' file and preset variables like 'set(ARRAKIS_DebugCMake ON CACHE BOOL \"\" FORCE)'")
    endif()
endfunction()

###
###

function(arrakis_generate_and_apply_export_header Target)
    include(GenerateExportHeader)
    generate_export_header("${Target}"
        EXPORT_FILE_NAME "export.h"
        PREFIX_NAME "ARRAKIS_"
    )
    target_compile_definitions("${Target}" PRIVATE "ARRAKIS_${Target}_EXPORTS")
endfunction()