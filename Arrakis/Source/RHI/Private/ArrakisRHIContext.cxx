#include "ArrakisRHI.h"
#include "ArrakisRHIContext.h"

ArrakisRHIContext::ArrakisRHIContext()
{
}

ArrakisRHIContext::ArrakisRHIContext(ArrakisRenderContext* aRenderContext)
 : mRender(aRenderContext)
{

}
