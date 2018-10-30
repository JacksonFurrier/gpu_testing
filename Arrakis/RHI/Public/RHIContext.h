#pragma once

#include <stdint.h>

#include "Core/Public/UniquePtr.h"
#include "RHI/Public/DynamicRHI.h"
#include "RHI/export.h"

class ComputeContext;
class RenderContext;
class Window;

//same as glfw context and mix-in parallel primitives and functionality
class ARRAKIS_RHI_EXPORT RHIContext
{
  public:
    RHIContext();
    RHIContext(UniquePtr<RenderContext>&& aRenderContext);
    virtual ~RHIContext() = default;

    virtual void AcquireBackBuffer() = 0;
    //virtual void Present() = 0;

    ComputeContext* getComputeContext() { return mCompute; }
    const ComputeContext* getComputeContext() const { return mCompute; }
    RenderContext* getRendererContext() { return mRender.get(); }
    const RenderContext* getRendererContext() const { return mRender.get(); }

  protected:
    ComputeContext* mCompute;
    UniquePtr<RenderContext> mRender;
};
