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
#include "RHI/Public/ArrakisDynamicRHI.h"

class ArrakisWindow;

//TODO:MP globals

extern ARRAKIS_RHI_EXPORT bool gIsRHIInitialized;

extern ARRAKIS_RHI_EXPORT bool gIsHardwareHomogeneous;

extern ARRAKIS_RHI_EXPORT bool gHasMultiAdapter;

extern ARRAKIS_RHI_EXPORT void ArrakisRHIPostInit();

extern ARRAKIS_RHI_EXPORT void ArrakisRHIExit();

//hacky but works!
#define VULKAN_DYNAMICALLYLOADED

//TODO:MPO remove this file