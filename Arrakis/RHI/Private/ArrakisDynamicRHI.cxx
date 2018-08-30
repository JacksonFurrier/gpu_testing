#include "RHI/Public/ArrakisRHI.h"
#include "RHI/Public/ArrakisShaderStageInfo.h"
#include "RHI/Public/ArrakisWindow.h"

ArrakisDynamicRHI* gDynamicRHI = nullptr;

void ArrakisRHIInit() {
    if (!gDynamicRHI) {
        //check if we can render on this platform
        gDynamicRHI = PlatformCreateDynamicRHI();
        if (gDynamicRHI) {
            //gDynamicRHI->RHIInit();
            //set render and compute context
        }
        else {
            //init software renderer, immediate mode
        }
    }
    else {
        //report error
    }
}

void ArrakisRHICreateDevice(ArrakisWindow* aWindow) {
    if (gDynamicRHI) {
        gDynamicRHI->RHIInit(aWindow);
    }
    else {
        //report error
    }
}