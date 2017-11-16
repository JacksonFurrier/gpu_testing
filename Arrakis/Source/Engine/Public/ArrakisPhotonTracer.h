#pragma once

#include "ArrakisLightManager.h"

class ArrakisPhotonTracer {
public:
    
    struct EmissionData {
        //TODO
    };

    struct TraceData {
        //TODO
    };

    ArrakisPhotonTracer(uint32_t aMaxPhotonCount, bool aVolumeOnly) : mMaxPhotonCount(aMaxPhotonCount), mVolumeOnly(aVolumeOnly) {}

    void EmitPhotons(uint32_t aNumPhotons, const ArrakisLightManager &aLightManager, uint8_t *aEmissionBufferPtr) const;
    void TracePhotons(uint32_t aNumPhotons, uint8_t *aEmissionBufferPtr, uint8_t *aTraceBufferPtr) const;

private:

    uint32_t mMaxPhotonCount;
    bool mVolumeOnly; //Photons will only be sent towards the volume. Photons still collide with meshes, if they get through the volume
};