set(BUILD_SHARED_LIBS "${ARRAKIS_BuildLibsAsShared}")
message(STATUS "ARRAKIS_BuildLibsAsShared: ${ARRAKIS_BuildLibsAsShared}")

###
###

include("Config/${CMAKE_CXX_COMILER_ID}")
# Previous line included OS_DEPENDENT_PREFIX. Now we have to use it.

###
###

add_library(ArrakisConfig INTERFACE)

target_link_libraries(ArrakisConfig INTERFACE CommonConfig)

target_include_directories(ArrakisConfig INTERFACE 
    ${PROJECT_SOURCE_DIR}
    ${PROJECT_BINARY_DIR}
    )

target_compile_options(ArrakisConfig INTERFACE
    "${OS_DEPENDENT_PREFIX}-Wno-c++98-compat"
    "${OS_DEPENDENT_PREFIX}-w" # TODO: this is temporary
    #"${OS_DEPENDENT_PREFIX}-Wall" later we should enable this
    #"${OS_DEPENDENT_PREFIX}-Werror" later we should enable this
    #"${OS_DEPENDENT_PREFIX}-Weverything" later we should enable this
    )

target_compile_definitions(ArrakisConfig INTERFACE
    $<$<CONFIG:Debug>:ARRAKIS_DEBUG>
    ARRAKIS_VERSION="${PROJECT_VERSION}"
    ARRAKIS_VERSION_MAJOR=${PROJECT_VERSION_MAJOR}
    ARRAKIS_VERSION_MINOR=${PROJECT_VERSION_MINOR}
    ARRAKIS_VERSION_PATCH=${PROJECT_VERSION_PATCH}
    ARRAKIS_VERSION_TWEAK=${PROJECT_VERSION_TWEAK}
    )

target_compile_definitions(ArrakisConfig INTERFACE
    $<$<PLATFORM_ID:Windows>:ARRAKIS_WINDOWS>
    $<$<PLATFORM_ID:Darwin>:ARRAKIS_MACOS>
    $<$<PLATFORM_ID:Linux>:ARRAKIS_LINUX>
    $<$<CXX_COMPILER_ID:Clang>:ARRAKIS_CLANG>
    )

###
###

add_library(ThirPartyConfig INTERFACE)

target_link_libraries(ThirPartyConfig INTERFACE CommonConfig)

###
###

if(${ARRAKIS_EnableAMDExtensions}) 
    message(FATAL_ERROR "TODO: unfinished switch")
endif()

if(${ARRAKIS_EnableAMDOptimization}) 
    message(FATAL_ERROR "TODO: unfinished switch")
endif()

if(${ARRAKIS_EnableNVExtensions}) 
    message(FATAL_ERROR "TODO: unfinished switch")
endif()
