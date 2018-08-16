#include "ArrakisRHIContext.h"
#include "ArrakisRHI.h"

ArrakisRHIContext::ArrakisRHIContext() {
}

ArrakisRHIContext::ArrakisRHIContext(ArrakisRenderContext* aRenderContext)
  : mRender(aRenderContext) {
}
