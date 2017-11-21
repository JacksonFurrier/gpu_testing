#pragma once

#define GLM_FORCE_RADIANS
#define GLM_FORCE_DEPTH_ZERO_TO_ONE
#include "glm/glm.hpp"
#include <glm/gtc/matrix_transform.hpp>

#include "ArrakisLightManager.h"
#include <vector>

class ArrakisPhotonTracer {
public:
    
    struct EmissionData {
        uint32_t lightSourceId;
        glm::vec3 energy;
        glm::vec3 direction;
        glm::vec3 position; //we might need area lights later

        EmissionData() {}
        EmissionData(uint32_t aLightSourceId, const glm::vec3 &aEnergy, const glm::vec3 &aDirection, const glm::vec3 &aPosition) :
                lightSourceId(aLightSourceId),
                energy(aEnergy),
                direction(aDirection),
                position(aPosition)
                {}
    };

    struct TraceData {
        uint32_t emissionId;
    };

    ArrakisPhotonTracer(uint32_t aMaxPhotonCount, bool aVolumeOnly) : mMaxPhotonCount(aMaxPhotonCount), mVolumeOnly(aVolumeOnly) {}
    virtual ~ArrakisPhotonTracer() {}

    void CreatePhotonMap(uint32_t aNumPhotons, const ArrakisLightManager &aLightManager);

protected:

    const uint32_t mMaxPhotonCount;
    const bool mVolumeOnly; //Photons will only be sent towards the volume. Photons still collide with meshes, if they get through the volume

    virtual void EmitPhotons(const std::vector<uint32_t> &aDistribution, const ArrakisLightManager &aLightManager) = 0;
    virtual void TracePhotons(uint32_t aNumPhotons) = 0;
};