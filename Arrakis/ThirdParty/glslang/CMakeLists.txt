# TODO:MP apply ThirdParty flags and defines on this directory

if(NOT ARRAKIS_DebugCMake)
    set(CMAKE_CXX_FLAGS "-w") # disable warnings from third party
endif()

set(BUILD_SHARED_LIBS OFF)
set(CMAKE_BUILD_WITH_INSTALL_RPATH ON)

set(ARRAKIS_MESSAGE_QUIET ON) # We dont care about much of third party messages

add_subdirectory("glslang.KhronosGroup.github" EXCLUDE_FROM_ALL)

set(ARRAKIS_MESSAGE_QUIET OFF)

set(EXEC_NAME "arrakis-glslangValidator")

set_target_properties(glslangValidator
    PROPERTIES 
        RUNTIME_OUTPUT_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
        RUNTIME_OUTPUT_NAME "${EXEC_NAME}"
    )

add_executable(ThirdParty.glslangValidator IMPORTED GLOBAL)

add_dependencies(ThirdParty.glslangValidator glslangValidator)

set_target_properties(ThirdParty.glslangValidator 
    PROPERTIES 
        IMPORTED_LOCATION "${CMAKE_CURRENT_BINARY_DIR}/${EXEC_NAME}${CMAKE_EXECUTABLE_SUFFIX}"
    )