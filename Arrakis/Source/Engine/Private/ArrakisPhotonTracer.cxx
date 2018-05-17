#include "ArrakisPhotonTracer.h"

#if defined(NDEBUG) && defined(__GNUC__)
#define U_ASSERT_ONLY __attribute__((unused))
#else
#define U_ASSERT_ONLY
#endif

void ArrakisPhotonTracer::CreatePhotonMap(std::vector<TraceData> *aBuffer, uint32_t aSceneHash)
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

    BuildBalanced3DTree(vPhotons);

    BakeLight(mVolume->getIGCount());

    mSceneHash = aSceneHash;
}


void ArrakisPhotonTracer::UpdatePhotons(const std::vector<TraceData> &aBuffer, ArrakisMeshManager *aMeshManager)
{
    if (!aMeshManager->DoesHavePhotons()) return;
    for (uint32_t i = 0; i < aMeshManager->mPhotonSize && i < aBuffer.size(); ++i) {
        for (uint32_t j = 0; j < 3; ++j) {
            auto &f = aMeshManager->mPrimitive.mFace[aMeshManager->mPhotonOffset + i*3 + j];
            glm::vec3 v0(aMeshManager->mPrimitive.mPosition[f.v0].x, aMeshManager->mPrimitive.mPosition[f.v0].y, aMeshManager->mPrimitive.mPosition[f.v0].z);
            glm::vec3 v1(aMeshManager->mPrimitive.mPosition[f.v1].x, aMeshManager->mPrimitive.mPosition[f.v1].y, aMeshManager->mPrimitive.mPosition[f.v1].z);
            glm::vec3 v2(aMeshManager->mPrimitive.mPosition[f.v2].x, aMeshManager->mPrimitive.mPosition[f.v2].y, aMeshManager->mPrimitive.mPosition[f.v2].z);
            v1 = v1 - v0 + glm::vec3(aBuffer[i].position);
            v2 = v2 - v0 + glm::vec3(aBuffer[i].position);
            v0 = glm::vec3(aBuffer[i].position);
            aMeshManager->mPrimitive.mPosition[f.v1] = v1;
            aMeshManager->mPrimitive.mPosition[f.v2] = v2;
            aMeshManager->mPrimitive.mPosition[f.v0] = v0;

            aMeshManager->mPrimitive.mColor[f.v0].r = aBuffer[i].energy.x*aMeshManager->mPhotonSize;
            aMeshManager->mPrimitive.mColor[f.v0].g = aBuffer[i].energy.y*aMeshManager->mPhotonSize;
            aMeshManager->mPrimitive.mColor[f.v0].b = aBuffer[i].energy.z*aMeshManager->mPhotonSize;
            aMeshManager->mPrimitive.mColor[f.v1].r = aBuffer[i].energy.x*aMeshManager->mPhotonSize;
            aMeshManager->mPrimitive.mColor[f.v1].g = aBuffer[i].energy.y*aMeshManager->mPhotonSize;
            aMeshManager->mPrimitive.mColor[f.v1].b = aBuffer[i].energy.z*aMeshManager->mPhotonSize;
            aMeshManager->mPrimitive.mColor[f.v2].r = aBuffer[i].energy.x*aMeshManager->mPhotonSize;
            aMeshManager->mPrimitive.mColor[f.v2].g = aBuffer[i].energy.y*aMeshManager->mPhotonSize;
            aMeshManager->mPrimitive.mColor[f.v2].b = aBuffer[i].energy.z*aMeshManager->mPhotonSize;
        }
    }
}