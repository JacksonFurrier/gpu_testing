#pragma once

#include "RHI/export.h"
//Lots of vendor independent query for the engine
//Set up multiple devices if necessary
//Set up profiling
//Set up HDR
//Vertex element support
//Streaming support
//Screen resolution if needed
//Custom Allocators
//ClearValues -> VR/AR
//Memory pools

//Include all Resources
#include "RHI/Public/DynamicRHI.h"

class Window;

//TODO:MP globals

extern ARRAKIS_RHI_EXPORT bool gIsRHIInitialized;

extern ARRAKIS_RHI_EXPORT bool gIsHardwareHomogeneous;

extern ARRAKIS_RHI_EXPORT bool gHasMultiAdapter;

extern ARRAKIS_RHI_EXPORT void RHIPostInit();

extern ARRAKIS_RHI_EXPORT void RHIExit();

//hacky but works!
#define VULKAN_DYNAMICALLYLOADED

//TODO:MPO remove this file