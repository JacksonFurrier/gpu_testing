set_property(GLOBAL PROPERTY USE_FOLDERS ON)

set(CMAKE_DEBUG_POSTFIX "d")
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})
set(CMAKE_EXPORT_COMPILE_COMMANDS 1 CACHE BOOL "If enabled, generates a compile_commands.json file.")

###
###

find_package(PythonInterp REQUIRED)

if (NOT ${PYTHONINTERP_FOUND})
message(FATAL_ERROR "Python is required. Install it.")
endif()

###
###

if (NOT ARRAKIS_DebugCMake)
    message(STATUS "ARRAKIS_DebugCMake: OFF --> A lot of things were silenced. Turn it off if you have some problem but no idea!")
    set(CMAKE_C_COMPILER_FORCED 1)
    set(CMAKE_CXX_COMPILER_FORCED 1)
    set(CMAKE_REQUIRED_QUIET ON) # Silents: Catch2
endif()

###
###

set(CMAKE_CONFIGURATION_TYPES Debug;Release)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug)
endif()

if(NOT "${CMAKE_BUILD_TYPE}" IN_LIST CMAKE_CONFIGURATION_TYPES)
    message(FATAL_ERROR "Unsupported configuration: ${CMAKE_BUILD_TYPE}")
endif()

# These flags were found in the generated CMakeCache.txt
# We can manipulate them here

#set(CMAKE_C_FLAGS "//DWIN32 /D_WINDOWS /W3")
#set(CMAKE_CXX_FLAGS "/DWIN32 /D_WINDOWS /W3 /GR /EHsc")
#set(CMAKE_EXE_LINKER_FLAGS "/machine:x64")

#set(CMAKE_C_FLAGS_DEBUG "/MDd /Zi /Ob0 /Od /RTC1")
#set(CMAKE_CXX_FLAGS_DEBUG "/MDd /Zi /Ob0 /Od /RTC1")
#set(CMAKE_EXE_LINKER_FLAGS_DEBUG "/debug /INCREMENTAL")

#set(CMAKE_C_FLAGS_RELEASE "/MD /O2 /Ob2 /DNDEBUG")
#set(CMAKE_CXX_FLAGS_RELEASE "/MD /O2 /Ob2 /DNDEBUG")
#set(CMAKE_EXE_LINKER_FLAGS_RELEASE "/INCREMENTAL:NO")

###
###

include("${CMAKE_SYSTEM_NAME}/Toolchain")

# platform toolchain file must preceeed enable_language
enable_language(C)
enable_language(CXX)

set(CMAKE_C_COMILER_ID "Clang")
set(CMAKE_CXX_COMILER_ID "Clang")

include("CompilerConfig/${CMAKE_CXX_COMILER_ID}")