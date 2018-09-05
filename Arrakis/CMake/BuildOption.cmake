option(ARRAKIS_RunUnitTestsToo "Enables Unit Test running part of the build process." ON)

option(ARRAKIS_EnableAMDExtensions "Enables support of AMD-specific extensions" OFF)

option(ARRAKIS_EnableAMDOptimization "Enable Ryzen optimiziation" OFF) # add compiler flags for CLANG/LLVM

option(ARRAKIS_EnableNVExtensions "Enables support of Nvidia-specific extensions" OFF) # TODO ADD GPU INFORMATION UP FRONT

#option(vEnableIntelOptimization "Enable Intel CPU optimiziation " OFF) # add compiler flags for CLANG/LLVM

# https://gitlab.kitware.com/cmake/cmake/issues/18315
option(ARRAKIS_UseLLVMLinker "Use LLVM linker instead of MSVC linker. (Requires: cmake patch)" OFF)

option(ARRAKIS_DebugCMake "Enable CMake debugging" OFF)

# TODO add BUILD_SHARED_LIBS
