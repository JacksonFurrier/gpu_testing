#include "ArrakisRHIContextVulkan.h"
#include "ArrakisRHI.h"

ArrakisRHIContextVulkan::ArrakisRHIContextVulkan() : ArrakisRHIContext() {
}

ArrakisRHIContextVulkan::ArrakisRHIContextVulkan(ArrakisRenderContext* aRenderContext)
  : ArrakisRHIContext(aRenderContext) {
}

ArrakisRHIContextVulkan::~ArrakisRHIContextVulkan() {
}

void ArrakisRHIContextVulkan::AcquireBackBuffer() {
    //TODO
}