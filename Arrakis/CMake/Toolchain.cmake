set_property(GLOBAL PROPERTY USE_FOLDERS ON)

set(CMAKE_C_COMPILER "C:/Program Files/LLVM/bin/clang-cl.exe")
set(CMAKE_CXX_COMPILER "C:/Program Files/LLVM/bin/clang-cl.exe")
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})
set(CMAKE_DEBUG_POSTFIX "d")

if(NOT EXISTS "$ENV{VULKAN_SDK}")
    message(FATAL_ERROR "Vulkan SDK should be installed.")
endif()


##############
# experimental

execute_process(
    COMMAND cmd.exe /C "vcvarsall.bat amd64 && SET > amd64.env")