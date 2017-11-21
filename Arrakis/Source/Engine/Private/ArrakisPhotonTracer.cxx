#include "ArrakisPhotonTracer.h"

#if defined(NDEBUG) && defined(__GNUC__)
#define U_ASSERT_ONLY __attribute__((unused))
#else
#define U_ASSERT_ONLY
#endif

void ArrakisPhotonTracer::CreatePhotonMap(uint32_t aNumPhotons, const ArrakisLightManager &aLightManager)
{
    //1. Density check
    std::vector<uint32_t> vPhotonPerLightSource(aLightManager.Size());
    uint32_t vPhotons = 0;
    for (uint32_t i = 0; i < vPhotonPerLightSource.size(); ++i) {
        vPhotonPerLightSource[i] = aNumPhotons/aLightManager.Size(); //temporaly solution
        vPhotons = vPhotonPerLightSource[i];
    }


    //2. Photon Emission
    EmitPhotons(vPhotonPerLightSource, aLightManager);

    //3. Trace photons
    TracePhotons(vPhotons);
}
