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

set(ARRAKIS_TREAT_AS_ERROR_PREFIX "")
if(ARRAKIS_TreatWarningAsError)
    set(ARRAKIS_TREAT_AS_ERROR_PREFIX "error=")
endif()

# Check Common/Diagnistic.h for macros to ignore some if valid.
target_compile_options(Arrakis.Config INTERFACE
    # Level 0 warnings: essential
    "${OS_DEPENDENT_PREFIX}-W${ARRAKIS_TREAT_AS_ERROR_PREFIX}inconsistent-missing-override"

    # Level 1 warnings
    
    "${OS_DEPENDENT_PREFIX}-W${ARRAKIS_TREAT_AS_ERROR_PREFIX}unused-argument"
    "${OS_DEPENDENT_PREFIX}-W${ARRAKIS_TREAT_AS_ERROR_PREFIX}unused-parameter"
    "${OS_DEPENDENT_PREFIX}-W${ARRAKIS_TREAT_AS_ERROR_PREFIX}unused-value"
    "${OS_DEPENDENT_PREFIX}-W${ARRAKIS_TREAT_AS_ERROR_PREFIX}unused-variable"

    # Level 2 warnings: Eat a chocolate (you deserve it) and 
    #   uncomment these if you finished the Level 1 ones. ^^
    
    #"${OS_DEPENDENT_PREFIX}-W${ARRAKIS_TREAT_AS_ERROR_PREFIX}unused-exception-parameter"
    #"${OS_DEPENDENT_PREFIX}-W${ARRAKIS_TREAT_AS_ERROR_PREFIX}return-stack-address"
    #"${OS_DEPENDENT_PREFIX}-W${ARRAKIS_TREAT_AS_ERROR_PREFIX}return-type"
    #"${OS_DEPENDENT_PREFIX}-W${ARRAKIS_TREAT_AS_ERROR_PREFIX}macro-redefined"
    #"${OS_DEPENDENT_PREFIX}-W${ARRAKIS_TREAT_AS_ERROR_PREFIX}sign-compare"
    #"${OS_DEPENDENT_PREFIX}-W${ARRAKIS_TREAT_AS_ERROR_PREFIX}ignored-qualifiers"


    # The following lines are the goal.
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
