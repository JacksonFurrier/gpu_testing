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

if(ARRAKIS_TreatWarningAsError1)
    target_compile_options(Arrakis.Config INTERFACE
        # Level 1 warnings    
        "${OS_DEPENDENT_PREFIX}-Werror=inconsistent-missing-override"
        "${OS_DEPENDENT_PREFIX}-Werror=unused-argument"
        "${OS_DEPENDENT_PREFIX}-Werror=unused-parameter"
        "${OS_DEPENDENT_PREFIX}-Werror=unused-value"
        "${OS_DEPENDENT_PREFIX}-Werror=unused-variable"
        )
endif()

if(ARRAKIS_TreatWarningAsError2)
    target_compile_options(Arrakis.Config INTERFACE
        # Level 2 warnings: Eat a chocolate (you deserve it)
        "${OS_DEPENDENT_PREFIX}-Werror=unused-exception-parameter"
        "${OS_DEPENDENT_PREFIX}-Werror=return-stack-address"
        "${OS_DEPENDENT_PREFIX}-Werror=return-type"
        "${OS_DEPENDENT_PREFIX}-Werror=macro-redefined"
        "${OS_DEPENDENT_PREFIX}-Werror=sign-compare"
        "${OS_DEPENDENT_PREFIX}-Werror=ignored-qualifiers"
        )
endif()

target_compile_options(Arrakis.Config INTERFACE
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

if("${CMAKE_SYSTEM_NAME}" STREQUAL "Windows")
    # Before VS 2017 15.8, the member type would non-conformingly have an alignment of only alignof(max_align_t). VS 2017 15.8 was fixed to handle this correctly, but the fix inherently changes layout and breaks binary compatibility (*only* for uses of aligned_storage with extended alignments). Please define either (1) _ENABLE_EXTENDED_ALIGNED_STORAGE to acknowledge that you understand this message and that you actually want a type with an extended alignment, or (2) _DISABLE_EXTENDED_ALIGNED_STORAGE to silence this message and get the old non-conformant behavior.
    target_compile_definitions(Arrakis.Config INTERFACE _ENABLE_EXTENDED_ALIGNED_STORAGE)
elseif("${CMAKE_SYSTEM_NAME}" STREQUAL "Linux")
    #target_compile_options(Arrakis.Config INTERFACE "${OS_DEPENDENT_PREFIX}-stdlib=libc++")
endif()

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
