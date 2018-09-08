set_property(GLOBAL PROPERTY USE_FOLDERS ON)

set(CMAKE_DEBUG_POSTFIX "d")
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})
set(CMAKE_EXPORT_COMPILE_COMMANDS 1 CACHE BOOL "If enabled, generates a compile_commands.json file.")

###
###

find_path(ARRAKIS_VCVARSALL_DIR "vcvarsall.bat"
    HINTS "${ARRAKIS_VCVARSALL_DIR}" # from argument(-D) or from user's file
        "c:\\Program Files (x86)\\Microsoft Visual Studio\\2017\\BuildTools\\VC\\Auxiliary\\Build"
    DOC "Path of the MSVC build-tool environment setter script's directory."
    )

if(NOT EXISTS "${ARRAKIS_VCVARSALL_DIR}/vcvarsall.bat")
    message(FATAL_ERROR "Couldn't find MSVC build-tool. You should provide a valid paramater to cmake like: cmake -D ARRAKIS_VCVARSALL_DIR=\"C:/.../...\" -G Ninja ../.. . (Currently: ${ARRAKIS_VCVARSALL_DIR})")
endif()

message(STATUS "Found vcvarsall.bat directory: ${ARRAKIS_VCVARSALL_DIR}")

###
###

find_package(PythonInterp REQUIRED)

if (NOT ${PYTHONINTERP_FOUND})
message(FATAL_ERROR "Python is required. Install it.")
endif()

set(ARRAKIS_TOOLCHAIN_ENV_PATH "${CMAKE_BINARY_DIR}/env.amd64.txt")

execute_process(
    COMMAND "${PYTHON_EXECUTABLE}" "${CMAKE_CURRENT_LIST_DIR}/setup_msvc_toolchain.py"
        "--arch" "amd64"
        "--vs-path" "${ARRAKIS_VCVARSALL_DIR}/vcvarsall.bat"
        "--out" "${ARRAKIS_TOOLCHAIN_ENV_PATH}"
    OUTPUT_VARIABLE ARRAKIS_MSVC_TOOL_DIR
    RESULT_VARIABLE
        ARRAKIS_GET_TOOLCHAIN_ENV_RESULT
    )

if(ARRAKIS_GET_TOOLCHAIN_ENV_RESULT)
    message(FATAL_ERROR "Couldn't generate toolchain env file: ${ARRAKIS_GET_TOOLCHAIN_ENV_RESULT}")
endif()

# this is why we don't need shell with vcvarsall.bat
set_property(GLOBAL PROPERTY RULE_LAUNCH_COMPILE "ninja -t msvc -e \"${ARRAKIS_TOOLCHAIN_ENV_PATH}\" --")
set_property(GLOBAL PROPERTY RULE_LAUNCH_LINK "ninja -t msvc -e \"${ARRAKIS_TOOLCHAIN_ENV_PATH}\" --")
# For custom target it isn't working because cmake adds an extra space charater after "--".
#   Happily, we don't need this for now.
#   set_property(GLOBAL PROPERTY RULE_LAUNCH_CUSTOM "ninja -t msvc -e \"${ARRAKIS_TOOLCHAIN_ENV_PATH}\" --")

unset(ARRAKIS_TOOLCHAIN_ENV_PATH)

###
###

find_path(ARRAKIS_LLVM_DIR "clang-cl.exe"
    HINTS "${ARRAKIS_LLVM_DIR}" # from argument(-D) or from user's file
        "C:/Program Files/LLVM/bin"
    DOC "Path of the LLVM binary directory."
    )

if(NOT IS_DIRECTORY "${ARRAKIS_LLVM_DIR}")
    message(FATAL_ERROR "Couldn't find LLVM dir. You should provide a valid paramater to cmake like: cmake -D ARRAKIS_LLVM_DIR=\"C:/...\" -G Ninja ../..")
endif()

message(STATUS "Found LLVM directory: ${ARRAKIS_LLVM_DIR}")

set(CMAKE_C_COMPILER "${ARRAKIS_LLVM_DIR}/clang-cl.exe")
set(CMAKE_CXX_COMPILER "${ARRAKIS_LLVM_DIR}/clang-cl.exe")

if (ARRAKIS_UseLLVMLinker)
    # Linker can work without CACHE after this issue or with patch mentined in it:
    #   https://gitlab.kitware.com/cmake/cmake/issues/18315
    set(CMAKE_LINKER "${ARRAKIS_LLVM_DIR}/lld-link.exe" CACHE FILEPATH "Linker")
else()
    # have to set manually because:: set(CMAKE_CXX_COMPILER_FORCED 1)
    set(CMAKE_LINKER "${ARRAKIS_MSVC_TOOL_DIR}/link.exe" CACHE FILEPATH "Linker")
endif()
message(STATUS "Linker: ${CMAKE_LINKER}")

###
###

if (NOT ARRAKIS_DebugCMake)
    message(STATUS "ARRAKIS_DebugCMake: OFF --> A lot of things were silenced. Turn it off if you have some problem but no idea!")
    set(CMAKE_C_COMPILER_FORCED 1)
    set(CMAKE_CXX_COMPILER_FORCED 1)
    set(CMAKE_REQUIRED_QUIET ON) # Silents: Catch2
endif()