#include "RHI/Public/ArrakisRHIContext.h"

#include "RHI/Public/ArrakisRHI.h"

ArrakisRHIContext::ArrakisRHIContext() {
}

ArrakisRHIContext::ArrakisRHIContext(ArrakisRenderContext* aRenderContext)
  : mRender(aRenderContext) {
}
