#include "RHIVulkan/Public/ArrakisRHIContextVulkan.h"
#include "RHI/Public/ArrakisRHI.h"

ArrakisRHIContextVulkan::ArrakisRHIContextVulkan() : ArrakisRHIContext() {
}

ArrakisRHIContextVulkan::ArrakisRHIContextVulkan(UniquePtr<ArrakisRenderContext>&& aRenderContext)
  : ArrakisRHIContext(std::move(aRenderContext)) {
}

ArrakisRHIContextVulkan::~ArrakisRHIContextVulkan() {
}

void ArrakisRHIContextVulkan::AcquireBackBuffer() {
    //TODO
}