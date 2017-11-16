#include "ArrakisPhotonTracer.h"

#if defined(NDEBUG) && defined(__GNUC__)
#define U_ASSERT_ONLY __attribute__((unused))
#else
#define U_ASSERT_ONLY
#endif

void ArrakisPhotonTracer::EmitPhotons(uint32_t aNumPhotons, const ArrakisLightManager &aLightManager, uint8_t *aEmissionBufferPtr) const
{
    //TODO
}

void ArrakisPhotonTracer::TracePhotons(uint32_t aNumPhotons, uint8_t *aEmissionBufferPtr, uint8_t *aTraceBufferPtr) const
{
    //TODO 
}