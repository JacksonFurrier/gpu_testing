#pragma once

#include <stdint.h>

#include "RHI/Public/ArrakisDynamicRHI.h"
#include "RHI/export.h"

class ArrakisComputeContext;
class ArrakisRenderContext;
class ArrakisWindow;

//same as glfw context and mix-in parallel primitives and functionality
class ARRAKIS_RHI_EXPORT ArrakisRHIContext
{
  public:
    ArrakisRHIContext();
    ArrakisRHIContext(ArrakisRenderContext* aRenderContext);
    ~ArrakisRHIContext() = default;

    virtual void AcquireBackBuffer() = 0;
    //virtual void Present() = 0;

    ArrakisComputeContext* getComputeContext() { return mCompute; }
    const ArrakisComputeContext* getComputeContext() const { return mCompute; }
    ArrakisRenderContext* getRendererContext() { return mRender; }
    const ArrakisRenderContext* getRendererContext() const { return mRender; }

  protected:
    ArrakisComputeContext* mCompute;
    ArrakisRenderContext* mRender;
};
