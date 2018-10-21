#pragma once

#include <stdint.h>

#include "Core/Public/UniquePtr.h"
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
    ArrakisRHIContext(UniquePtr<ArrakisRenderContext>&& aRenderContext);
    virtual ~ArrakisRHIContext() = default;

    virtual void AcquireBackBuffer() = 0;
    //virtual void Present() = 0;

    ArrakisComputeContext* getComputeContext() { return mCompute; }
    const ArrakisComputeContext* getComputeContext() const { return mCompute; }
    ArrakisRenderContext* getRendererContext() { return mRender.get(); }
    const ArrakisRenderContext* getRendererContext() const { return mRender.get(); }

  protected:
    ArrakisComputeContext* mCompute;
    UniquePtr<ArrakisRenderContext> mRender;
};
