#pragma once

#define GLM_FORCE_RADIANS
#define GLM_FORCE_DEPTH_ZERO_TO_ONE
#include "glm/glm.hpp"
#include <glm/gtc/matrix_transform.hpp>

#include "ArrakisLightManager.h"
#include "ArrakisTimeManager.h"
#include <vector>

class ArrakisPhotonTracer {
public:
    
    struct EmissionParameters {
        uint32_t offset;
        uint32_t count;
        uint32_t lightid;

        EmissionParameters() {}
        EmissionParameters(uint32_t aOffset, uint32_t aCount, uint32_t aLightid) : offset(aOffset), count(aCount), lightid(aLightid) {}
    };

    struct EmissionData {
        //uint32_t lightSourceId;
        glm::vec4 energy;
        glm::vec4 direction;
        glm::vec4 position; //we might need area lights later

        EmissionData() {}
        EmissionData(/*uint32_t aLightSourceId,*/ const glm::vec4 &aEnergy, const glm::vec4 &aDirection, const glm::vec4 &aPosition) :
                //lightSourceId(aLightSourceId),
                energy(aEnergy),
                direction(aDirection),
                position(aPosition)
                {}
    };

    struct TraceData {
        glm::uvec4 data;
        glm::vec4 energy;
        glm::vec4 position;
    };

    ArrakisPhotonTracer(const ArrakisLightManager &aLightManager, uint32_t aMaxPhotonCount, bool aVolumeOnly) : mLightManager(&aLightManager), mMaxPhotonCount(aMaxPhotonCount), mVolumeOnly(aVolumeOnly) {}
    virtual ~ArrakisPhotonTracer() {}

    void CreatePhotonMap();

protected:

    const ArrakisLightManager *mLightManager;
    const uint32_t mMaxPhotonCount;
    const bool mVolumeOnly; //Photons will only be sent towards the volume. Photons still collide with meshes, if they get through the volume

    virtual void CreateVisibilityMap() = 0;
    virtual void EmitPhotons(const std::vector<uint32_t> &aDistribution) = 0;
    virtual void TracePhotons(uint32_t aNumPhotons) = 0;
};