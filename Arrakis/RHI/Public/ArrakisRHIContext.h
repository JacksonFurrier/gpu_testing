#pragma once

#include "RHI/arrakisrhi_export.h"
#include <stdint.h>

#include "RHI/Public/ArrakisDynamicRHI.h"

class ArrakisComputeContext;
class ArrakisRenderContext;
class ArrakisWindow;

//same as glfw context and mix-in parallel primitives and functionality
class ARRAKISRHI_EXPORT ArrakisRHIContext
{
  public:
    ArrakisRHIContext();
    ArrakisRHIContext(ArrakisRenderContext* aRenderContext);
    ~ArrakisRHIContext() = default;

    virtual void AcquireBackBuffer() = 0;
    //virtual void Present() = 0;
  protected:
    ArrakisComputeContext* mCompute;
    ArrakisRenderContext* mRender;
};

inline ARRAKISRHI_EXPORT ArrakisWindow* ContextCreateWindow(uint32_t aWidth, uint32_t aHeight,
                                                            const char* aTitle, void* aWindow) {
    return RHICreateWindow(aWidth, aHeight, aTitle, aWindow);
}

inline ARRAKISRHI_EXPORT void MakeContext(ArrakisWindow* aWindow) {
    return RHISetContext(aWindow);  //simplification Context can contain render or compute caps too
}

inline void DispatchComputeShader(
  const ArrakisRenderContext* aContext, uint32_t aGroupCountX = 0, uint32_t aGroupCountY = 0,
  uint32_t aGroupCountZ = 0)  //TODO Default value should be 1, not 0
{
    aContext->RHIDispatchComputeShader(aGroupCountX, aGroupCountY, aGroupCountZ);
}

inline void AcquireBackbuffer() {
    return RHIAcquireBackbuffer();
}

inline void Present() {
    RHIEndFrame();
}