set(BUILD_SHARED_LIBS "${ARRAKIS_BuildLibsAsShared}")
message(STATUS "ARRAKIS_BuildLibsAsShared: ${ARRAKIS_BuildLibsAsShared}")

###
###

add_library(ArrakisConfig INTERFACE)

add_library(ThirPartyConfig INTERFACE)


set(COMMON_FALGS 
    #"-std=c++17"
    "/std:c++17"
    "-Xclang"
    "-fcolor-diagnostics"
    "-ferror-limit=10"
    )
target_compile_options(ArrakisConfig INTERFACE ${COMMON_FALGS})
target_compile_options(ThirPartyConfig INTERFACE ${COMMON_FALGS})


set(COMMON_DEFINES
    "_DEBUG"
    "UNICODE"
    "_UNICODE"
    )
target_compile_definitions(ArrakisConfig INTERFACE ${COMMON_DEFINES})
target_compile_definitions(ThirPartyConfig INTERFACE ${COMMON_DEFINES})


target_compile_options(ArrakisConfig INTERFACE
    "-Wno-c++98-compat"
    "-w" # TODO: this is temporary
    #"-Wall" later we should enable this
    #"-Werror" later we should enable this
    #"-Weverything" later we should enable this
    )

target_compile_definitions(ArrakisConfig INTERFACE
    ARRAKIS_VERSION="${PROJECT_VERSION}"
    ARRAKIS_VERSION_MAJOR=${PROJECT_VERSION_MAJOR}
    ARRAKIS_VERSION_MINOR=${PROJECT_VERSION_MINOR}
    ARRAKIS_VERSION_PATCH=${PROJECT_VERSION_PATCH}
    ARRAKIS_VERSION_TWEAK=${PROJECT_VERSION_TWEAK}
    )

if(WIN32)
    target_compile_definitions(ArrakisConfig INTERFACE ARRAKIS_WINDOWS)
else()
    message(FATAL_ERROR "Unsupported platform.")
endif()

if ("${CMAKE_CXX_COMPILER_ID}" STREQUAL "Clang")
    target_compile_definitions(ArrakisConfig INTERFACE ARRAKIS_CLANG)
else()
    message(FATAL_ERROR "Unsupported compiler.")
endif()

target_compile_definitions(ArrakisConfig INTERFACE
    $<$<CONFIG:Debug>:ARRAKIS_DEBUG>
    $<$<BOOL:${ARRAKIS_EnableAMDExtensions}>:ARRAKIS_AMD_EXTENSIONS>
    $<$<BOOL:${ARRAKIS_EnableAMDOptimization}>:ARRAKIS_ENABLE_RYZEN_OPT>
    $<$<BOOL:${ARRAKIS_EnableNVExtensions}>:ARRAKIS_NV_EXTENSIONS>
    )

target_include_directories(ArrakisConfig INTERFACE 
    ${PROJECT_SOURCE_DIR}
    ${PROJECT_BINARY_DIR}
    )


target_compile_options(ThirPartyConfig INTERFACE 
    )

target_compile_definitions(ThirPartyConfig INTERFACE
    )

target_include_directories(ThirPartyConfig INTERFACE 
    )