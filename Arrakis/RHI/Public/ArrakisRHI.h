#pragma once

#include "RHI/arrakisrhi_export.h"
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

extern ARRAKISRHI_EXPORT bool gIsRHIInitialized;

extern ARRAKISRHI_EXPORT bool gIsHardwareHomogeneous;

extern ARRAKISRHI_EXPORT bool gHasMultiAdapter;

extern ARRAKISRHI_EXPORT void ArrakisRHIInit();

extern ARRAKISRHI_EXPORT void ArrakisRHICreateDevice(ArrakisWindow* aWindow);

extern ARRAKISRHI_EXPORT void ArrakisRHIPostInit();

extern ARRAKISRHI_EXPORT void ArrakisRHIExit();

//hacky but works!
#define VULKAN_DYNAMICALLYLOADED