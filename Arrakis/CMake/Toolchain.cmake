#Global settings
set(CMAKE_C_COMPILER "C:/Program Files/LLVM/bin/clang-cl.exe")
set(CMAKE_CXX_COMPILER "C:/Program Files/LLVM/bin/clang-cl.exe")
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})
set(CMAKE_DEBUG_POSTFIX "d")


#Global settings for optimization 
set_property(GLOBAL PROPERTY USE_FOLDERS ON)

option(vEnableAMDExtenesions "Enables support of AMD-specific extensions" OFF)
option(vEnableAMDOptimization "Enable Ryzen optimiziation" OFF) # add compiler flags for CLANG/LLVM

option(vEnableNVExtensions "Enables support of Nvidia-specific extensions" OFF) # TODO ADD GPU INFORMATION UP FRONT

option(vEnableIntelOptimization "Enable Intel CPU optimiziation " OFF) # add compiler flags for CLANG/LLVM

option(CMAKE_DEBUG "Enable CMake debugging" OFF)

if(vEnableAMDExtenesions)
    add_definitions(-DAMD_EXTENSIONS)
endif(vEnableAMDExtenesions)

if(vEnableNVExtensions)
    add_definitions(-DNV_EXTENSIONS)
endif(vEnableNVExtensions)

if(vEnableAMDOptimization)
    add_definitions(-DENABLE_RYZEN_OPT)
endif(vEnableAMDOptimization)
