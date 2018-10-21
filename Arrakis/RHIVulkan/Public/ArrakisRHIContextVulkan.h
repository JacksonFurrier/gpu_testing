#pragma once
#include "RHI/Public/ArrakisRHIContext.h"

class ArrakisRHIContextVulkan final : public ArrakisRHIContext
{
  public:
    ArrakisRHIContextVulkan();
    ArrakisRHIContextVulkan(UniquePtr<ArrakisRenderContext>&& aRenderContext);
    ~ArrakisRHIContextVulkan();

    void AcquireBackBuffer() override;

  private:
};