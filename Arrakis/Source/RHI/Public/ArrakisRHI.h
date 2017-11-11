#pragma once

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
#include "ArrakisDynamicRHI.h"

extern bool gIsRHIInitialized;

extern bool gIsHardwareHomogeneous;

extern void ArrakisRHIInit();

extern void ArrakisRHIPostInit();

extern void ArrakisRHIExit();