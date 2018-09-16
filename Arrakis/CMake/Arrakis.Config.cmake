set(BUILD_SHARED_LIBS "${ARRAKIS_BuildLibsAsShared}")
message(STATUS "ARRAKIS_BuildLibsAsShared: ${ARRAKIS_BuildLibsAsShared}")

###
###

add_library(Arrakis.Config INTERFACE)
add_library(Config ALIAS Arrakis.Config)

target_link_libraries(Arrakis.Config INTERFACE Config.Common)

target_include_directories(Arrakis.Config INTERFACE 
    ${PROJECT_SOURCE_DIR}
    ${PROJECT_BINARY_DIR}
    )

target_compile_options(Arrakis.Config INTERFACE
    "${OS_DEPENDENT_PREFIX}-Wno-c++98-compat"
    )

target_compile_options(Arrakis.Config INTERFACE
    "${OS_DEPENDENT_PREFIX}-w" # TODO: this is temporary
    #"${OS_DEPENDENT_PREFIX}-Wall" later we should enable this
    #"${OS_DEPENDENT_PREFIX}-Werror" later we should enable this
    #"${OS_DEPENDENT_PREFIX}-Weverything" later we should enable this
    )

target_compile_definitions(Arrakis.Config INTERFACE
    $<$<CONFIG:Debug>:ARRAKIS_DEBUG>
    ARRAKIS_VERSION="${PROJECT_VERSION}"
    ARRAKIS_VERSION_MAJOR=${PROJECT_VERSION_MAJOR}
    ARRAKIS_VERSION_MINOR=${PROJECT_VERSION_MINOR}
    ARRAKIS_VERSION_PATCH=${PROJECT_VERSION_PATCH}
    ARRAKIS_VERSION_TWEAK=${PROJECT_VERSION_TWEAK}
    )

target_compile_definitions(Arrakis.Config INTERFACE
    $<$<PLATFORM_ID:Windows>:ARRAKIS_WINDOWS>
    $<$<PLATFORM_ID:Darwin>:ARRAKIS_MACOS>
    $<$<PLATFORM_ID:Linux>:ARRAKIS_LINUX>
    $<$<CXX_COMPILER_ID:Clang>:ARRAKIS_CLANG>
    )

###
###

add_library(ThirParty.Config INTERFACE)

target_link_libraries(ThirParty.Config INTERFACE Config.Common)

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
