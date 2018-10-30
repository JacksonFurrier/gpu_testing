#include "RHIVulkan/Public/RHIContextVulkan.h"
#include "RHI/Public/RHI.h"

RHIContextVulkan::RHIContextVulkan() : RHIContext() {
}

RHIContextVulkan::RHIContextVulkan(UniquePtr<RenderContext>&& aRenderContext)
  : RHIContext(std::move(aRenderContext)) {
}

RHIContextVulkan::~RHIContextVulkan() {
}

void RHIContextVulkan::AcquireBackBuffer() {
    //TODO
}