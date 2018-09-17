option(ARRAKIS_RunUnitTestsToo "Enables Unit Test running part of the build process." ON)

option(ARRAKIS_EnableAMDExtensions "Enables support of AMD-specific extensions" OFF)

option(ARRAKIS_EnableAMDOptimization "Enable Ryzen optimiziation" OFF) # add compiler flags for CLANG/LLVM

option(ARRAKIS_EnableNVExtensions "Enables support of Nvidia-specific extensions" OFF) # TODO ADD GPU INFORMATION UP FRONT

#option(vEnableIntelOptimization "Enable Intel CPU optimiziation " OFF) # add compiler flags for CLANG/LLVM

option(ARRAKIS_UseLLVMLinker "Use LLVM linker instead of MSVC linker. (Requires: cmake patch)" ON)

option(ARRAKIS_DebugCMake "Enable CMake debugging" OFF)

option(ARRAKIS_BuildLibsAsShared "Libraries are building as static(OFF) or shared(ON)" ON)

option(ARRAKIS_TreatWarningAsError1 "(Common/Diagnistic.h) We want to get rid of the warnings. We cant do it once. This is a helper option. Set ON for warning elimination." OFF)
option(ARRAKIS_TreatWarningAsError2 "(Common/Diagnistic.h) We want to get rid of more warnings. We cant do it once. This is a helper option. Set ON for warning elimination." OFF)