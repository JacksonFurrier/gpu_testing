#include "ArrakisPhotonTracer.h"

#if defined(NDEBUG) && defined(__GNUC__)
#define U_ASSERT_ONLY __attribute__((unused))
#else
#define U_ASSERT_ONLY
#endif

void ArrakisPhotonTracer::CreatePhotonMap(std::vector<glm::vec3> *aBuffer, uint32_t aSceneHash)
{
    if (aSceneHash == mSceneHash) return;
    ArrakisTimer vTimer(ArrakisTimer::TimerData("Photon map"));
    //1. Density check
    std::vector<uint32_t> vPhotonPerLightSource(mLightManager->Size());
    uint32_t vPhotons = 0;
    for (uint32_t i = 0; i < vPhotonPerLightSource.size(); ++i) {
        vPhotonPerLightSource[i] = mMaxPhotonCount/mLightManager->Size(); //temporaly solution
        vPhotons += vPhotonPerLightSource[i];
    }

    CreateVisibilityMap();


    //2. Photon Emission
    EmitPhotons(vPhotonPerLightSource);

    //3. Trace photons
    TracePhotons(vPhotons, aBuffer);

    mSceneHash = aSceneHash;
}
