#include "RHI/Public/ArrakisRHIContext.h"

#include "RHI/Public/ArrakisRHI.h"

ArrakisRHIContext::ArrakisRHIContext() {
}

ArrakisRHIContext::ArrakisRHIContext(UniquePtr<ArrakisRenderContext>&& aRenderContext)
  : mRender(std::move(aRenderContext)) {
}
