#pragma once

#define GLM_FORCE_RADIANS
#define GLM_FORCE_DEPTH_ZERO_TO_ONE
#include "glm/glm.hpp"
#include <glm/gtc/matrix_transform.hpp>

#include "ArrakisLightManager.h"
#include "ArrakisMeshManager.h"
#include "ArrakisTimeManager.h"
#include "ArrakisVolumeData.h"
#include <vector>

class ArrakisPhotonTracer {
public:
    
    struct EmissionParameters {
        glm::vec4 eyepos;
	    glm::vec4 dir[6];
	    glm::vec4 up[6];
        uint32_t offset;
        uint32_t count;
        uint32_t lightid;

        EmissionParameters() {}
        EmissionParameters(uint32_t aOffset, uint32_t aCount, uint32_t aLightid,
        glm::vec3 aEyePos, const std::vector<glm::vec3> &aDir, const std::vector<glm::vec3> &aUp) : offset(aOffset), count(aCount), lightid(aLightid), eyepos(aEyePos, 0) {
            for (int i = 0; i < 6; ++i) {
                dir[i] = glm::vec4(aDir[i], 0);
                up[i] = glm::vec4(aUp[i], 0);
            }
        }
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
        glm::ivec4 data;            //photonindex, left child, right child (next node), space partitioning
        glm::vec4 energy;
        glm::vec4 position;
        glm::vec4 direction;
        glm::vec4 surface;
        glm::vec4 domainMin;
        glm::vec4 domainMax;
    };

    struct IrradianceCacheEntry {
        //glm::ivec4 data;            //photonindex, left child, next node, space partitioning
        glm::vec4 pos;
        ArrakisVolumeData::SphericalHarmonics sh;
    };

    struct TracerVertex {
        glm::vec4 p0;           //p0.xyz; material
        glm::vec4 p1;
        glm::vec4 p2;
    };

    struct RandomState {
        float value;
    };

    ArrakisPhotonTracer(const ArrakisLightManager &aLightManager, const ArrakisMeshManager &aMeshManager, const ArrakisVolumeData &aVolume, uint32_t aMaxPhotonCount, bool aVolumeOnly) : mLightManager(&aLightManager), mMeshManager(&aMeshManager), mVolume(&aVolume), mMaxPhotonCount(aMaxPhotonCount), mMaxIGCount(IGCount(aMaxPhotonCount)), mVolumeOnly(aVolumeOnly) {}
    virtual ~ArrakisPhotonTracer() {}

    void CreatePhotonMap(std::vector<TraceData> *aBuffer, uint32_t aSceneHash = 1);
    void UpdatePhotons(const std::vector<TraceData> &aBuffer, ArrakisMeshManager *aMeshManager);

protected:

    virtual uint32_t IGCount(uint32_t aPhotons) const {return aPhotons/4;}

    uint32_t mSceneHash = 0;

    const ArrakisLightManager *mLightManager;
    const ArrakisMeshManager *mMeshManager;
    const ArrakisVolumeData *mVolume;
    const uint32_t mMaxPhotonCount;
    const uint32_t mMaxIGCount;     //TODO: remove ot use this
    const bool mVolumeOnly; //Photons will only be sent towards the volume. Photons still collide with meshes, if they get through the volume

    virtual void CreateVisibilityMap() = 0;
    virtual void EmitPhotons(const std::vector<uint32_t> &aDistribution) = 0;
    virtual void TracePhotons(uint32_t aNumPhotons, std::vector<TraceData> *aBuffer) = 0;
    virtual void BuildBalanced3DTree(uint32_t aNumPhotons) = 0;
    virtual void BakeLight(uint32_t aLeafCount) = 0;
};