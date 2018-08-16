cmake_minimum_required(VERSION 3.11)

LIST(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/CMake/") 

include(Toolchain)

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

set(CMAKE_DEBUG_POSTFIX "d")

project(Arrakis LANGUAGES CXX)

include(ThirdPartyGet)
include(ThirdPartyFind)
configure_file("${CMAKE_BINARY_DIR}/_deps/sdl2-src/lib/x64/SDL2.dll" "${CMAKE_BINARY_DIR}/Arrakis/Source/Engine/SDL2.dll" COPYONLY) #copy SDL2 dll

enable_testing()
add_subdirectory(Arrakis)
