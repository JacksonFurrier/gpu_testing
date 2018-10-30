#include "RHI/Public/RHIContext.h"

#include "RHI/Public/RHI.h"

RHIContext::RHIContext() {
}

RHIContext::RHIContext(UniquePtr<RenderContext>&& aRenderContext)
  : mRender(std::move(aRenderContext)) {
}
