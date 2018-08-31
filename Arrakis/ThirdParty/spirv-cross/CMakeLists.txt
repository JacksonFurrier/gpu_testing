set(CMAKE_CXX_FLAGS "-w") # disable warnings from third party
add_definitions(-DSPIRV_CROSS_EXCEPTIONS_TO_ASSERTIONS=1)

add_subdirectory(SPIRV-Cross-e14bf77b1ac99943aa27c6b9f6446ea2c4a824f7 EXCLUDE_FROM_ALL)

set(EXEC_NAME "arrakis-spirv-cross")

set_target_properties(spirv-cross
    PROPERTIES 
        RUNTIME_OUTPUT_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
        RUNTIME_OUTPUT_NAME "${EXEC_NAME}"
    )

if (WIN32)
    set(EXEC_NAME "${EXEC_NAME}.exe")
endif()

add_executable(ThirdParty-spirv-cross IMPORTED GLOBAL)

add_dependencies(ThirdParty-spirv-cross spirv-cross)

set_target_properties(ThirdParty-spirv-cross 
    PROPERTIES 
        IMPORTED_LOCATION "${CMAKE_CURRENT_BINARY_DIR}/${EXEC_NAME}"
    )