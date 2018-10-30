#pragma once
#include "RHI/Public/RHIContext.h"

class RHIContextVulkan final : public RHIContext
{
  public:
    RHIContextVulkan();
    RHIContextVulkan(UniquePtr<RenderContext>&& aRenderContext);
    ~RHIContextVulkan();

    void AcquireBackBuffer() override;

  private:
};