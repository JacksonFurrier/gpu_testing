if(NOT ARRAKIS_DebugCMake)
    set(CMAKE_CXX_FLAGS "-w") # disable warnings from third party
endif()

add_definitions(-DSPIRV_CROSS_EXCEPTIONS_TO_ASSERTIONS=1)
set(CMAKE_BUILD_WITH_INSTALL_RPATH ON)

add_subdirectory("SPIRV-Cross.ZenoVisionLimited.gitlab" EXCLUDE_FROM_ALL)

set(EXEC_NAME "arrakis-spirv-cross")

set_target_properties(spirv-cross
    PROPERTIES 
        RUNTIME_OUTPUT_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
        RUNTIME_OUTPUT_NAME "${EXEC_NAME}"
    )

add_executable(ThirdParty.SPIRV-Cross IMPORTED GLOBAL)

add_dependencies(ThirdParty.SPIRV-Cross spirv-cross)

set_target_properties(ThirdParty.SPIRV-Cross 
    PROPERTIES 
        IMPORTED_LOCATION "${CMAKE_CURRENT_BINARY_DIR}/${EXEC_NAME}${CMAKE_EXECUTABLE_SUFFIX}"
    )