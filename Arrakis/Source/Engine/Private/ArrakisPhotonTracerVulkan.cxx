#include "ArrakisPhotonTracerVulkan.h"

#include <iostream>

#if defined(NDEBUG) && defined(__GNUC__)
#define U_ASSERT_ONLY __attribute__((unused))
#else
#define U_ASSERT_ONLY
#endif

#ifndef M_PI
    #define M_PI 3.14159265358979323846
#endif

ArrakisPhotonTracerVulkan::ArrakisPhotonTracerVulkan(const ArrakisLightManager &aLightManager, const ArrakisMeshManager &aMeshManager, const ArrakisVolumeData &aVolume, uint32_t aMaxPhotonCount, bool aVolumeOnly, VkDevice &aDevice, ArrakisRenderContextVulkan::tPtr aRenderContext, const std::vector<VkMemoryPropertyFlags> *aMemoryFlags, VkBuffer aInnerVolumeBuffer, VkBuffer aLeafVolumeBuffer, VkBuffer aMaterialBuffer, const VkPipelineVertexInputStateCreateInfo &aVertexInputInfo, const VkPipelineInputAssemblyStateCreateInfo &aInputAssemblyInfo) : 
    ArrakisPhotonTracer(aLightManager, aMeshManager, aVolume, aMaxPhotonCount, aVolumeOnly),
    mDevice(aDevice),
    mShaderManager(std::make_shared<ArrakisShaderManagerVulkan>()),
    mRenderContext(aRenderContext),
    mInnerVolumeBuffer(aInnerVolumeBuffer),
    mLeafVolumeBuffer(aLeafVolumeBuffer),
    mVertexInputInfo(aVertexInputInfo),
    mMaterialBuffer(aMaterialBuffer),
    mInputAssemblyInfo(aInputAssemblyInfo)
{
    SetUpVulkan(*aMemoryFlags);
}

void ArrakisPhotonTracerVulkan::EmitPhotons(const std::vector<uint32_t> &aDistribution)
{
    //just for now
    WriteLightSources();
    WriteRandom();

    uint32_t vOffset = 0;
    ArrakisTimer vTimer(ArrakisTimer::TimerData("Photon emission", "Photon map"));
    for (uint32_t i = 0; i < aDistribution.size(); ++i) {
        ComputeEmission(vOffset, aDistribution[i], i);
        vOffset += aDistribution[i];
        vTimer.Record();
    }
    vTimer.Stop(false);



    VkResult U_ASSERT_ONLY vResult;

    /*{
        uint8_t *vData;
        vResult = vkMapMemory(mDevice, mMemory, mVMBitMemOffset, mVMBitSize, 0, reinterpret_cast<void **>(&vData));
        float *vBufferData = reinterpret_cast<float *>(vData + sizeof(glm::uvec4));
        assert(vResult == VK_SUCCESS);

        float prev = -1;
        for (int i = 0; i < 6*mVMBitCount_perSide; ++i) {

            if (i % mVMBitCount_perSide == 0) std::cout<<"side beginning"<<std::endl;

            if (prev != vBufferData[i] || i % mVMBitCount_perSide == 0) {
                std::cout<<"#"<<i<<": "<<vBufferData[i]<<std::endl;
            }

            prev = vBufferData[i];

        }
        std::cout<<"---"<<std::endl;
    }*/




    //VkResult U_ASSERT_ONLY vResult;

    int w,h;
    w = 2;
    h = 2;

    std::vector<std::vector<int>> distribution = std::vector<std::vector<int>>(w, std::vector<int>(h, 0));
    std::vector<int> sides(6);


    std::vector<ArrakisPhotonTracer::EmissionData> vBuffer(vOffset);
    ArrakisPhotonTracer::EmissionData *vBufferData;
    vResult = vkMapMemory(mDevice, mMemory, mPhotonMemOffset, mPhotonSize, 0, reinterpret_cast<void **>(&vBufferData));
    assert(vResult == VK_SUCCESS);
    float numunsuccesfull = 0;
    for (int i = 0; i < vOffset; ++i) {
        vBuffer[i] = *vBufferData;
        int x,y;
        x = vBuffer[i].direction.x * w;
        y = vBuffer[i].direction.y * h;
        if (vBuffer[i].direction.z >= 0 && vBuffer[i].direction.z < 6) sides[int(vBuffer[i].direction.z)]++;
        if (vBuffer[i].direction.z < 0) numunsuccesfull++;
        else if (x >= 0 && x < w && y >= 0 && y < h) distribution[x][y]++;
        vBufferData++;
    }
    numunsuccesfull /= vOffset;


    vkUnmapMemory(mDevice, mMemory);

}

void ArrakisPhotonTracerVulkan::TracePhotons(uint32_t aNumPhotons, std::vector<TraceData> *aBuffer)
{
    ArrakisTimer vTimer(ArrakisTimer::TimerData("Tracing photons", "Photon map"));
    {
        ArrakisTimer vTimer(ArrakisTimer::TimerData("Writing vertices", "Tracing photons"));
        std::vector<TracerVertex> vVertices;
        for (uint32_t i = 0; i < mMeshManager->GetNumPrimitives(); ++i) {
            TracerVertex v;
            auto &face = mMeshManager->GetPrimitives().mFace[i];
            v.p0 = glm::vec4(mMeshManager->GetPrimitives().mPosition[face.v0].x, mMeshManager->GetPrimitives().mPosition[face.v0].y, mMeshManager->GetPrimitives().mPosition[face.v0].z, mMeshManager->GetPrimitives().mMaterials[face.v0]);
            v.p1 = glm::vec4(mMeshManager->GetPrimitives().mPosition[face.v1].x, mMeshManager->GetPrimitives().mPosition[face.v1].y, mMeshManager->GetPrimitives().mPosition[face.v1].z, 0);
            v.p2 = glm::vec4(mMeshManager->GetPrimitives().mPosition[face.v2].x, mMeshManager->GetPrimitives().mPosition[face.v2].y, mMeshManager->GetPrimitives().mPosition[face.v2].z, 0);

            //v.c0 = glm::vec4(mMeshManager->GetPrimitives().mColor[face.v0].r, mMeshManager->GetPrimitives().mColor[face.v0].g, mMeshManager->GetPrimitives().mColor[face.v0].b, 0);
            //v.c1 = glm::vec4(mMeshManager->GetPrimitives().mColor[face.v1].r, mMeshManager->GetPrimitives().mColor[face.v1].g, mMeshManager->GetPrimitives().mColor[face.v1].b, 0);
            //v.c2 = glm::vec4(mMeshManager->GetPrimitives().mColor[face.v2].r, mMeshManager->GetPrimitives().mColor[face.v2].g, mMeshManager->GetPrimitives().mColor[face.v2].b, 0);
            vVertices.push_back(v);
        }

        WriteTracerVertices(vVertices);
    }
    {
        ArrakisTimer vTimer(ArrakisTimer::TimerData("Running tracer", "Tracing photons"));
        RunCumputeShader(mTracePipeline, mTracePipelineLayout, mTraceDescriptorSet, aNumPhotons, 1, 1, NUM_BLOCKS_TRACE);
    }

    {
        ArrakisTimer vTimer(ArrakisTimer::TimerData("copying photons", "Tracing photons"));
        VkResult U_ASSERT_ONLY vResult;

        if (aBuffer != nullptr) {
            //uint32_t vInvalidPhotons = 0;
            //uint32_t v0Photons = 0;
            //glm::vec3 vEnergy(0,0,0);
            aBuffer->resize(aNumPhotons);
            ArrakisPhotonTracer::TraceData *vBufferData;
            vResult = vkMapMemory(mDevice, mMemory, mTraceMemOffset, mTraceSize, 0, reinterpret_cast<void **>(&vBufferData));
            assert(vResult == VK_SUCCESS);
            for (int i = 0; i < aNumPhotons; ++i) {
                (*aBuffer)[i] = vBufferData[i];
                //if (length(vBufferData[i].direction) < 0.1f) vInvalidPhotons++;     // == 0
                //else if (length(vBufferData[i].energy) < 0.1f) v0Photons++;     // == 0
                //vEnergy += glm::vec3(vBufferData[i].energy);
                //vBufferData++;
            }
            vkUnmapMemory(mDevice, mMemory);
            /*std::cout<<"Photons out of scene: "<<vInvalidPhotons<<"/"<< aNumPhotons<<" ("<<(100*vInvalidPhotons/ aNumPhotons)<<"%)"<<std::endl;
            std::cout<<"Photons with 0 energy: "<<v0Photons<<"/"<< aNumPhotons<<" ("<<(100*v0Photons/ aNumPhotons)<<"%)"<<std::endl;
            std::cout<<"Total energy: "<<vEnergy.x<<" "<<vEnergy.y<<" "<<vEnergy.z<<std::endl;*/
        }
    }
}

void ArrakisPhotonTracerVulkan::CreateVisibilityMap()
{

}

void ArrakisPhotonTracerVulkan::ComputeEmission(uint32_t aOffset, uint32_t aCount, uint32_t aLightIndex)
{
    //Render camera view

    glm::vec3 vLightDir = glm::normalize(GetLightDirection((*mLightManager)[aLightIndex]));
    std::vector<glm::vec3> vUps(6);
    std::vector<glm::vec3> vDirs(6);
    vDirs[0] = vLightDir; //front
    vUps[0] = glm::vec3(0,1,0);
    if (abs(glm::dot(vUps[0], vDirs[0])) == 1.0) vUps[0] = -glm::dot(vUps[0], vDirs[0])*glm::vec3(0,0,1);
    vDirs[1] =-vLightDir; //back
    vUps[1] = -vUps[0];
    vDirs[2] = vUps[0] - vDirs[0] * glm::dot(vDirs[0], vUps[0]); //up
    if (glm::length(vDirs[2]) > 0) vDirs[2] = glm::normalize(vDirs[2]);
    else vDirs[2] = glm::vec3(0, 0, 1);
    vUps[2] = -vDirs[0];
    vDirs[3] =-vDirs[2]; //down
    vUps[3] = -vUps[2];
    vDirs[4] = glm::cross(vDirs[0], vDirs[2]); //right
    vUps[4] = vDirs[2];
    vDirs[5] = -vDirs[4]; //left
    vUps[5] = vDirs[2];
    


    float aspect = static_cast<float>(mVMapWidth) / static_cast<float>(mVMapHeight);

    // Vulkan clip space has inverted Y and half Z.
    const glm::mat4 clip(1.0f, 0.0f, 0.0f, 0.0f,
                             0.0f, -1.0f, 0.0f, 0.0f,
                             0.0f, 0.0f, 0.5f, 0.5f,
                             0.0f, 0.0f, 0.0f, 1.0f);

    float vSomeMagicNumberIDonTUnderstand = 3.0f/4.0f;
    const glm::mat4 vProjection = glm::perspective(static_cast<float>(vSomeMagicNumberIDonTUnderstand * 2.0f*M_PI/4.0f), aspect, 0.01f, 50.0f);  //bouding box is 50x50x50, all corners are visible from the middle this way

    //3/2 * 2.0f*M_PI/4   /2.0f

    const float vNear = 10;  //the bounding box is 50 wide -> vNear < 50/4 = 12.5

    /*uint32_t vSize = mVMapWidth;
    uint32_t offset = 0;
    while (vSize/2 > 1) {
        offset = offset + vSize*vSize;
        vSize = vSize/2;
    } //to get the last offset
*/

    ArrakisTimer vTimer(ArrakisTimer::TimerData("Visibility map", "Photon emission"));
    for (uint32_t i = 0; i < 1; ++i) { //6 sides of the lightbox
        //glm::vec3 vUp2 = vUp;
        //if (abs(glm::dot(vUp2, vDirs[i])) == 1.0) vUp2 = -glm::dot(vUp2, vDirs[i])*vDirs[0];
        const glm::mat4 vView = glm::lookAt((*mLightManager)[aLightIndex].mPos, (*mLightManager)[aLightIndex].mPos+vDirs[i], vUps[i]);
        WriteCameraParameters(CameraData(clip*vProjection*vView, glm::mat4(), glm::vec4((*mLightManager)[aLightIndex].mPos, 1),glm::vec4(vNear, 0, 0, 0)));
        WriteVMBitDim(glm::uvec4(mVMapWidth, mVMapHeight, i*mVMBitCount_perSide, 0));
        RenderVisibilityMap(mLightFrameBuffers[i]);

        BuildVMap(i);
        vTimer.Record();
    }
    vTimer.Stop(false);


    VkResult U_ASSERT_ONLY vResult;

    /*uint8_t *vData;
    vResult = vkMapMemory(mDevice, mMemory, mVMBitMemOffset, mVMBitSize, 0, reinterpret_cast<void **>(&vData));
    float *vBufferData = reinterpret_cast<float *>(vData + sizeof(glm::uvec4));
    assert(vResult == VK_SUCCESS);

    float prev = -1;
    for (int i = 0; i < 6*mVMBitCount_perSide; ++i) {

        if (i % mVMBitCount_perSide == 0) std::cout<<"side beginning"<<std::endl;

        if (prev != vBufferData[i] || i % mVMBitCount_perSide == 0) {
            std::cout<<"#"<<i<<": "<<vBufferData[i]<<std::endl;
        }

        prev = vBufferData[i];

    }
    std::cout<<"---"<<std::endl;*/

    /*for (uint32_t side = 0; side < 6; ++side) {
        std::cout<<"Side"<<std::endl;
        uint32_t vSize = mVMapWidth;
        uint32_t offset = side*mVMBitCount_perSide;
        uint32_t vResolutionx = 64;
        uint32_t vResolutiony = 32;
        while (vSize >= 1) {
            std::cout<<"layer: "<<vSize<<std::endl;
            if (vSize < vResolutionx) vResolutionx = vSize;
            uint32_t rsizex = vSize/vResolutionx;
            if (vSize < vResolutiony) vResolutiony = vSize;
            uint32_t rsizey = vSize/vResolutiony;

            for (uint32_t y = 0; y < vResolutiony; ++y) {
                std::cout<<"|";
                for (uint32_t x = 0; x < vResolutionx; ++x) {
                    double sum = 0;
                    double mx = 0.0001;
                    uint32_t cnt = 0;
                    for (uint32_t yy = y*rsizey; yy < (y+1)*rsizey && yy < vSize; ++yy) {
                        for (uint32_t xx = x*rsizex; xx < (x+1)*rsizex && xx < vSize; ++xx) {
                            sum += vBufferData[xx + yy*vSize + offset];
                            cnt++;
                            if (vBufferData[xx + yy*vSize + offset] > mx) mx = vBufferData[xx + yy*vSize + offset];
                        }
                    }
                    //std::cout<<" "<<sum<<":";
                    sum /= mx*cnt;
                    if (sum > 1) sum = 1;
                    if (sum < 0) sum = 0;
                    const std::string chars = " .,:;?oqOQM&@";
                    std::cout<<chars[(chars.length()-1)*sum];
                }
                std::cout<<"|"<<std::endl;
            }
            
            std::cout<<"-----"<<std::endl;
            offset = offset + vSize*vSize;
            vSize = vSize/2;
        }
    }
    std::cout<<"-----"<<std::endl;

    vkUnmapMemory(mDevice, mMemory);*/
    /*vSize = mVMapWidth;
    offset = 0;
    std::vector<std::vector<float>> vValues;
    while (vSize >= 2) {
        vValues.resize(vValues.size()+1);
        float sum = 0;
        int count = 0;
        for (int y = 0; y < vSize; ++y) {
            for (int x = 0; x < vSize; ++x) {
                sum += vBufferData[x + y*vSize + offset];
                count++;
                vValues[vValues.size()-1].push_back(vBufferData[x + y*vSize + offset]);
            }
        }
        std::cout<<sum<<" "<<count<<std::endl;


        offset = offset + vSize*vSize;
        vSize = vSize/2;
    }
    std::cout<<std::endl;*/



    /*void* data;
    vkMapMemory(mDevice, mLightFrameMemory, mLightOffsets[0], VK_WHOLE_SIZE, 0, &data);
    uint8_t* dataBytes = reinterpret_cast<uint8_t*>(data);
    for (int i = 0; i < mVMapWidth; ++i) {
        for (int j = 0; j < mVMapHeight; ++j) {
            std::cout<<
        }
    }
    vkUnmapMemory(device, stagingImageMemory);*/

    //Emit photons

    WriteVMBitDim(glm::uvec4(mVMapWidth, mVMapHeight, 0, 0));

    WritemEmissionParameters(EmissionParameters(aOffset, aCount, aLightIndex, (*mLightManager)[aLightIndex].mPos, vDirs, vUps));

    RunCumputeShader(mEmitPipeline, mEmitPipelineLayout, mEmitDescriptorSet, aCount, 1, 1, NUM_BLOCKS_EMIT);
}

void ArrakisPhotonTracerVulkan::WriteLightSources()
{
    VkResult U_ASSERT_ONLY vResult;

    uint8_t *vBufferData;
    vResult = vkMapMemory(mDevice, mMemory, mLightSourceMemOffset, mLightSourceSize, 0, reinterpret_cast<void **>(&vBufferData));
    assert(vResult == VK_SUCCESS);

    mLightManager->Write(vBufferData);

    vkUnmapMemory(mDevice, mMemory);
}

void ArrakisPhotonTracerVulkan::WriteIGPositions()
{
    VkResult U_ASSERT_ONLY vResult;

    IrradianceCacheEntry *vBufferData;
    vResult = vkMapMemory(mDevice, mMemory, mIGOffset, mIGSize, 0, reinterpret_cast<void **>(&vBufferData));
    assert(vResult == VK_SUCCESS);
    std::vector<std::pair<glm::uvec4, glm::vec4>> vCacheData;
    mVolume->ListLeaves(vCacheData);

    //std::cout<<"asd"<<std::endl;

    for (auto c : vCacheData) {
        glm::uvec3 size = glm::uvec3(c.first);
        for (uint32_t x = 0; x < size.x; ++x) {
            for (uint32_t y = 0; y < size.y; ++y) {
                for (uint32_t z = 0; z < size.z; ++z) {
                    uint32_t offset = c.first.w;
                    glm::vec4 pos = c.second;
                    glm::vec3 diff = glm::vec3(pos.w) / glm::vec3(size-glm::uvec3(1));
                    //diff = glm::vec3(0);
                    vBufferData[offset + x*size.y*size.z + y*size.z + z].pos = glm::vec4(glm::vec3(pos) + diff*glm::vec3(x,y,z), 1);
                    //std::cout<<offset + x*size.y*size.z + y*size.z + z<<std::endl;
                    //std::cout<<vBufferData[offset + x*size.y*size.z + y*size.z + z].pos.x<<" "<<vBufferData[offset + x*size.y*size.z + y*size.z + z].pos.y<<" "<<vBufferData[offset + x*size.y*size.z + y*size.z + z].pos.z<<std::endl;
                }
            }
        }
    }
    /*for (uint32_t i = 0; i < mMaxPhotonCount; ++i) {
        vBufferData[i].value = (float)(i+1) / (float)mMaxPhotonCount;
    }*/

    vkUnmapMemory(mDevice, mMemory);
}

void ArrakisPhotonTracerVulkan::WriteRandom()       //could be done in a shader
{
    VkResult U_ASSERT_ONLY vResult;

    RandomState *vBufferData;
    vResult = vkMapMemory(mDevice, mMemory, mRandomOffset, mRandomSize, 0, reinterpret_cast<void **>(&vBufferData));
    assert(vResult == VK_SUCCESS);

    for (uint32_t i = 0; i < mMaxPhotonCount; ++i) {
        vBufferData[i].value = (float)(i+1) / (float)mMaxPhotonCount;
    }

    vkUnmapMemory(mDevice, mMemory);
}

void ArrakisPhotonTracerVulkan::WriteVMBitDim(const glm::uvec4 &aData)
{
    VkResult U_ASSERT_ONLY vResult;

    glm::uvec4 *vBufferData;
    vResult = vkMapMemory(mDevice, mMemory, mVMBitMemOffset, mVMBitSize, 0, reinterpret_cast<void **>(&vBufferData));
    assert(vResult == VK_SUCCESS);

    *vBufferData = aData;
    /*int vSize = mVMapWidth;
    float *vValues = reinterpret_cast<float*>(vBufferData+1);
    for (int y = 0; y < vSize; ++y) {
        for (int x = 0; x < vSize; ++x) {
            vValues[x + y*vSize] = y%3 == 0 ? 1 : 0.1;
        }
    }*/

    vkUnmapMemory(mDevice, mMemory);
}

void ArrakisPhotonTracerVulkan::WriteVMBitParam(const BitMapParams &aData)
{
    VkResult U_ASSERT_ONLY vResult;

    BitMapParams *vBufferData;
    vResult = vkMapMemory(mDevice, mMemory, mVMBitParamMemOffset, mVMBitParamSize, 0, reinterpret_cast<void **>(&vBufferData));
    assert(vResult == VK_SUCCESS);

    *vBufferData = aData;

    vkUnmapMemory(mDevice, mMemory);
}

void ArrakisPhotonTracerVulkan::WriteTracerVertices(const std::vector<TracerVertex> &aVertices)
{
    VkResult U_ASSERT_ONLY vResult;

    uint8_t *vData;
    TracerVertex *vBufferData;
    glm::uvec4 *vBufferSize;
    vResult = vkMapMemory(mDevice, mMemory, mTracerVerticesMemOffset, mTracerVerticesSize, 0, reinterpret_cast<void **>(&vData));
    assert(vResult == VK_SUCCESS);

    vBufferSize = reinterpret_cast<glm::uvec4*>(vData);
    vBufferData = reinterpret_cast<TracerVertex*>(vData + sizeof(glm::uvec4));
    //*vBufferData = aData;
    //std::cout<<aVertices.size()<<std::endl;
    *vBufferSize = glm::uvec4(aVertices.size(), 0, 0, 0);
    for (uint32_t i = 0; i < aVertices.size(); ++i) {
        vBufferData[i] = aVertices[i];
        //std::cout<<vBufferData[i].p0.x<<" "<<vBufferData[i].p0.y<<" "<<vBufferData[i].p0.z<<"   "<<vBufferData[i].p1.x<<" "<<vBufferData[i].p1.y<<" "<<vBufferData[i].p1.z<<"   "<<vBufferData[i].p2.x<<" "<<vBufferData[i].p2.y<<" "<<vBufferData[i].p2.z<<std::endl;
    }

    vkUnmapMemory(mDevice, mMemory);
}

void ArrakisPhotonTracerVulkan::WriteCameraParameters(const CameraData& aCamData)
{
    VkResult U_ASSERT_ONLY vResult;

    CameraData *vBufferData;
    vResult = vkMapMemory(mDevice, mMemory, mVMapMemOffset, mVMapSize, 0, reinterpret_cast<void **>(&vBufferData));
    assert(vResult == VK_SUCCESS);

    *vBufferData = aCamData;

    vkUnmapMemory(mDevice, mMemory);
}

void ArrakisPhotonTracerVulkan::WritemEmissionParameters(const EmissionParameters &aParams)
{
    VkResult U_ASSERT_ONLY vResult;

    EmissionParameters *vBufferData;
    vResult = vkMapMemory(mDevice, mMemory, mEmissionParamMemOffset, mEmissionParamSize, 0, reinterpret_cast<void **>(&vBufferData));
    assert(vResult == VK_SUCCESS);

    *vBufferData = aParams;

    vkUnmapMemory(mDevice, mMemory);
}

void ArrakisPhotonTracerVulkan::BuildVMap(int aSideIndex)
{
    //TODO: The visibility.frag shader does not discard distant fragements
    assert(mVMapWidth == mVMapHeight);
    uint32_t vSize = mVMapWidth;
    uint32_t offset = 0;
    while (vSize/2 >= 1) {
        assert(vSize % 2 == 0);
        WriteVMBitParam(BitMapParams(glm::uvec4(vSize, vSize, offset + aSideIndex*mVMBitCount_perSide, 0), glm::uvec4(vSize/2, vSize/2, offset + vSize*vSize + aSideIndex*mVMBitCount_perSide, 0)));
        RunCumputeShader(mVMapBuilderPipeline, mVMapBuilderPipelineLayout, mVMapBuilderDescriptorSet, vSize/2, vSize/2, 1, NUM_BLOCKS_VMBUILDER);
        offset = offset + vSize*vSize;
        vSize = vSize/2;
    }

    /*{
        VkResult U_ASSERT_ONLY vResult;

        uint8_t *vData;
        vResult = vkMapMemory(mDevice, mMemory, mVMBitMemOffset, mVMBitSize, 0, reinterpret_cast<void **>(&vData));
        float *vBufferData = reinterpret_cast<float *>(vData + sizeof(glm::uvec4));
        assert(vResult == VK_SUCCESS);


        vSize = mVMapWidth;
        offset = 0;
        std::vector<std::vector<float>> vValues;
        while (vSize >= 2) {
            vValues.resize(vValues.size()+1);
            float sum = 0;
            int count = 0;
            for (int y = 0; y < vSize; ++y) {
                for (int x = 0; x < vSize; ++x) {
                    sum += vBufferData[x + y*vSize + offset];
                    count++;
                    vValues[vValues.size()-1].push_back(vBufferData[x + y*vSize + offset]);
                }
            }
            std::cout<<sum<<" "<<count<<std::endl;


            offset = offset + vSize*vSize;
            vSize = vSize/2;
        }
        std::cout<<std::endl;


        vkUnmapMemory(mDevice, mMemory);
    }*/
}

void ArrakisPhotonTracerVulkan::WriteDescriptorSet()
{
    std::vector<VkDescriptorBufferInfo> vDescriptorBufferInfo(NUM_BLOCKS_EMIT + NUM_BLOCKS_TRACE + NUM_BLOCKS_VISMAP + NUM_BLOCKS_VMBUILDER + NUM_BLOCKS_LIGHTMAP);
    std::vector<VkWriteDescriptorSet> vDesctiptorWrites(NUM_BLOCKS_EMIT + NUM_BLOCKS_TRACE + NUM_BLOCKS_VISMAP + NUM_BLOCKS_VMBUILDER + NUM_BLOCKS_LIGHTMAP);

    uint32_t vIndex = 0;
    MakeDescriptorWriteInfo(0, mEmissionParamBuffer, mEmitDescriptorSet, vDescriptorBufferInfo[vIndex], vDesctiptorWrites[vIndex]); vIndex++;
    MakeDescriptorWriteInfo(1, mPhotonBuffer, mEmitDescriptorSet, vDescriptorBufferInfo[vIndex], vDesctiptorWrites[vIndex]); vIndex++;
    MakeDescriptorWriteInfo(2, mLightSourceBuffer, mEmitDescriptorSet, vDescriptorBufferInfo[vIndex], vDesctiptorWrites[vIndex]); vIndex++;
    MakeDescriptorWriteInfo(3, mVMBitStageBuffer, mEmitDescriptorSet, vDescriptorBufferInfo[vIndex], vDesctiptorWrites[vIndex]); vIndex++;
    MakeDescriptorWriteInfo(0, mPhotonBuffer, mTraceDescriptorSet, vDescriptorBufferInfo[vIndex], vDesctiptorWrites[vIndex]); vIndex++;
    MakeDescriptorWriteInfo(1, mInnerVolumeBuffer, mTraceDescriptorSet, vDescriptorBufferInfo[vIndex], vDesctiptorWrites[vIndex]); vIndex++;
    MakeDescriptorWriteInfo(2, mLeafVolumeBuffer, mTraceDescriptorSet, vDescriptorBufferInfo[vIndex], vDesctiptorWrites[vIndex]); vIndex++;
    MakeDescriptorWriteInfo(3, mTraceBuffer, mTraceDescriptorSet, vDescriptorBufferInfo[vIndex], vDesctiptorWrites[vIndex]); vIndex++;
    MakeDescriptorWriteInfo(4, mTracerVertices, mTraceDescriptorSet, vDescriptorBufferInfo[vIndex], vDesctiptorWrites[vIndex]); vIndex++;
    MakeDescriptorWriteInfo(5, mRandomBuffer, mTraceDescriptorSet, vDescriptorBufferInfo[vIndex], vDesctiptorWrites[vIndex]); vIndex++;
    MakeDescriptorWriteInfo(6, mMaterialBuffer, mTraceDescriptorSet, vDescriptorBufferInfo[vIndex], vDesctiptorWrites[vIndex]); vIndex++;
    MakeDescriptorWriteInfo(0, mVMapBuffer, mVisibilityMapDescriptorSet, vDescriptorBufferInfo[vIndex], vDesctiptorWrites[vIndex]); vIndex++;
    MakeDescriptorWriteInfo(1, mVMBitStageBuffer, mVisibilityMapDescriptorSet, vDescriptorBufferInfo[vIndex], vDesctiptorWrites[vIndex]); vIndex++;
    MakeDescriptorWriteInfo(0, mVMBitStageBuffer, mVMapBuilderDescriptorSet, vDescriptorBufferInfo[vIndex], vDesctiptorWrites[vIndex]); vIndex++;
    MakeDescriptorWriteInfo(1, mVMBitParamBuffer, mVMapBuilderDescriptorSet, vDescriptorBufferInfo[vIndex], vDesctiptorWrites[vIndex]); vIndex++;
    //MakeDescriptorWriteInfo(0, mInnerVolumeBuffer, mLightMapDescriptorSet, vDescriptorBufferInfo[vIndex], vDesctiptorWrites[vIndex]); vIndex++;
    //MakeDescriptorWriteInfo(1, mLeafVolumeBuffer, mLightMapDescriptorSet, vDescriptorBufferInfo[vIndex], vDesctiptorWrites[vIndex]); vIndex++;
    MakeDescriptorWriteInfo(0, mTraceBuffer, mLightMapDescriptorSet, vDescriptorBufferInfo[vIndex], vDesctiptorWrites[vIndex]); vIndex++;
    MakeDescriptorWriteInfo(1, mIGBuffer, mLightMapDescriptorSet, vDescriptorBufferInfo[vIndex], vDesctiptorWrites[vIndex]); vIndex++;


    vkUpdateDescriptorSets(mDevice, static_cast<uint32_t>(vDesctiptorWrites.size()), vDesctiptorWrites.data(), 0, VK_NULL_HANDLE);
}

void ArrakisPhotonTracerVulkan::SetUpVulkan(const std::vector<VkMemoryPropertyFlags>& aMemoryFlags)
{
    CreateDescriptorSetLayouts();
    CreateDescriptorPool();
    CreateDescriptorSets();
    CreateBuffers();
    CreateBufferMemories(aMemoryFlags);
    WriteDescriptorSet();
    CreatePipelineLayouts();
    CreateShaderStages();
    CreateRenderPasses();
    CreatePipelines();
    CreateCommandPool();
    CreateFrameBuffers(aMemoryFlags);
    vkGetDeviceQueue(mDevice, mRenderContext->mComputeQueueFamily, 0, &mComputeQueue);
    vkGetDeviceQueue(mDevice, mRenderContext->mGraphicsQueueFamily, 0, &mGraphicsQueue);
}

void ArrakisPhotonTracerVulkan::CreateBufferMemories(const std::vector<VkMemoryPropertyFlags>& aMemoryFlags)
{
    CreateBufferMemory(aMemoryFlags, 
        {mEmissionParamBuffer, mPhotonBuffer, mLightSourceBuffer, mTraceBuffer, mVMapBuffer, mVMBitStageBuffer, mVMBitParamBuffer, mTracerVertices, mRandomBuffer, mIGBuffer},
        {&mEmissionParamMemOffset, &mPhotonMemOffset, &mLightSourceMemOffset, &mTraceMemOffset, &mVMapMemOffset, &mVMBitMemOffset, &mVMBitParamMemOffset, &mTracerVerticesMemOffset, &mRandomOffset, &mIGOffset}
    );
}

void ArrakisPhotonTracerVulkan::CreateBuffers()
{
    mEmissionParamSize = sizeof(ArrakisPhotonTracer::EmissionParameters);
    CreateBuffer(mEmissionParamBuffer, mEmissionParamSize);
    mPhotonSize = sizeof(ArrakisPhotonTracer::EmissionData) * mMaxPhotonCount;
    CreateBuffer(mPhotonBuffer, mPhotonSize);
    mLightSourceSize = mLightManager->GetBufferSize();
    CreateBuffer(mLightSourceBuffer, mLightSourceSize);
    mTraceSize = sizeof(ArrakisPhotonTracer::TraceData) * mMaxPhotonCount + sizeof(glm::ivec4);
    CreateBuffer(mTraceBuffer, mTraceSize);
    //TODO: calculate IG count
    mIGSize = sizeof(ArrakisPhotonTracer::IrradianceCacheEntry) * mVolume->getIGCount() + sizeof(glm::ivec4);
    CreateBuffer(mIGBuffer, mIGSize);
    mVMapSize = sizeof(CameraData);
    CreateBuffer(mVMapBuffer, mVMapSize);
    //n^2 + n^2/4 + n^2/16 ... = n^2 * (1 + q + q^2 + ...) = n^2 * 1/(1-q)
    //q = 1/4 -> 1/(1-q) = 1/(1-1/4) = 1/(3/4) = 4/3
    mVMBitCount_perSide = mVMapWidth * mVMapHeight * 4 / 3; // = Sum layers + 4/3 -> integer conversion -> sum layers + 1
    mVMBitSize = 6*mVMBitCount_perSide* sizeof(float) + sizeof(glm::uvec4);  //*3/2 for the other layers (they are 1/4 the size of the previous layer)
    CreateBuffer(mVMBitStageBuffer, mVMBitSize);
    mVMBitParamSize = sizeof(BitMapParams);
    CreateBuffer(mVMBitParamBuffer, mVMBitParamSize);
    mTracerVerticesSize = sizeof(TracerVertex)*mMeshManager->GetNumPrimitives() + sizeof(glm::uvec4);
    CreateBuffer(mTracerVertices, mTracerVerticesSize);
    mRandomSize = sizeof(ArrakisPhotonTracer::RandomState) * mMaxPhotonCount;
    CreateBuffer(mRandomBuffer, mRandomSize);
}

void ArrakisPhotonTracerVulkan::CreateDescriptorSets()
{
    CreateDescriptorSet(mEmitDescriptorSet, mEmitDescriptorSetLayout, 1);
    CreateDescriptorSet(mTraceDescriptorSet, mTraceDescriptorSetLayout, 1);
    CreateDescriptorSet(mVisibilityMapDescriptorSet, mVisibilityMapDescriptorSetLayout, 1);
    CreateDescriptorSet(mVMapBuilderDescriptorSet, mVMapBuilderDescriptorSetLayout, 1);
    CreateDescriptorSet(mLightMapDescriptorSet, mLightMapDescriptorSetLayout, 1);
}

void ArrakisPhotonTracerVulkan::CreateDescriptorSetLayouts()
{
    CreateDescriptorSetLayout(mEmitDescriptorSetLayout, {1,1,1,1}, {VK_SHADER_STAGE_COMPUTE_BIT, VK_SHADER_STAGE_COMPUTE_BIT, VK_SHADER_STAGE_COMPUTE_BIT,VK_SHADER_STAGE_COMPUTE_BIT});
    CreateDescriptorSetLayout(mTraceDescriptorSetLayout, {1,1,1,1,1,1,1}, {VK_SHADER_STAGE_COMPUTE_BIT,VK_SHADER_STAGE_COMPUTE_BIT,VK_SHADER_STAGE_COMPUTE_BIT,VK_SHADER_STAGE_COMPUTE_BIT,VK_SHADER_STAGE_COMPUTE_BIT,VK_SHADER_STAGE_COMPUTE_BIT,VK_SHADER_STAGE_COMPUTE_BIT});
    CreateDescriptorSetLayout(mVisibilityMapDescriptorSetLayout, {1, 1}, {VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT, VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT});
    CreateDescriptorSetLayout(mVMapBuilderDescriptorSetLayout, {1,1}, {VK_SHADER_STAGE_COMPUTE_BIT,VK_SHADER_STAGE_COMPUTE_BIT});
    CreateDescriptorSetLayout(mLightMapDescriptorSetLayout, {1,1}, {VK_SHADER_STAGE_COMPUTE_BIT,VK_SHADER_STAGE_COMPUTE_BIT});
}

void ArrakisPhotonTracerVulkan::CreatePipelineLayouts()
{
    CreatePipelineLayout(mEmitPipelineLayout, {mEmitDescriptorSetLayout});
    CreatePipelineLayout(mTracePipelineLayout, {mTraceDescriptorSetLayout});
    CreatePipelineLayout(mVisibilityMapPipelineLayout, {mVisibilityMapDescriptorSetLayout});
    CreatePipelineLayout(mVMapBuilderPipelineLayout, {mVMapBuilderDescriptorSetLayout});
    CreatePipelineLayout(mLightMapPipelineLayout, {mLightMapDescriptorSetLayout});
}

void ArrakisPhotonTracerVulkan::CreatePipelines()
{
    CreatePipeline(mEmitPipeline, mEmitPipelineLayout, mEmitShaderStage);
    CreatePipeline(mTracePipeline, mTracePipelineLayout, mTraceShaderStage);
    CreateGraphicsPipeline(mVisibilityMapPipeline, mVisibilityMapPipelineLayout, mLightCameraRenderPass, {mVMapVertexShaderStage, mVMapFragmentShaderStage}, mVertexInputInfo, mInputAssemblyInfo);
    CreatePipeline(mVMapBuilderPipeline, mVMapBuilderPipelineLayout, mVMapBuilderShaderStage);
    CreatePipeline(mLightMapPipeline, mLightMapPipelineLayout, mLightMapShaderStage);
}

void ArrakisPhotonTracerVulkan::CreateShaderStages()
{
    CreateShaderStage("D:/Arrakis/Arrakis/Shaders/photonemission.comp", mEmitShaderStage);
    CreateShaderStage("D:/Arrakis/Arrakis/Shaders/photontracer.comp", mTraceShaderStage);
    CreateShaderStage("D:/Arrakis/Arrakis/Shaders/visibility.vert", mVMapVertexShaderStage);
    CreateShaderStage("D:/Arrakis/Arrakis/Shaders/visibility.frag", mVMapFragmentShaderStage);
    CreateShaderStage("D:/Arrakis/Arrakis/Shaders/lightmapbuilder.comp", mVMapBuilderShaderStage);
    CreateShaderStage("D:/Arrakis/Arrakis/Shaders/lightmap.comp", mLightMapShaderStage);
}

void ArrakisPhotonTracerVulkan::CreateRenderPasses()
{
    CreateRenderPass(mLightCameraRenderPass);
}

void ArrakisPhotonTracerVulkan::CreateFrameBuffers(const std::vector<VkMemoryPropertyFlags>& aMemoryFlags)
{
    mLightFrameBuffers.resize(6);  //cube around light source
    mLightImageViews.resize(12);    //color attachment as well
    mLightImages.resize(12);
    mLightOffsets.resize(12);
    VkFormat vFormat = mRenderContext->FindDepthFormat();
    for (uint32_t i = 0; i < 6; ++i) {
        CreateImage(mVMapWidth, mVMapHeight, vFormat, VK_IMAGE_TILING_OPTIMAL, VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT, mLightImages[i]);
    }
    for (uint32_t i = 6; i < mLightImages.size(); ++i) {
        CreateImage(mVMapWidth, mVMapHeight, mRenderContext->mFormat, VK_IMAGE_TILING_OPTIMAL, VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT, mLightImages[i]);
    }
    CreateImageMemory(aMemoryFlags, mLightImages, mLightOffsets, mLightFrameMemory);
    for (uint32_t i = 0; i < 6; ++i) {
        CreateImageView(mLightImages[i], vFormat, VK_IMAGE_ASPECT_DEPTH_BIT, mLightImageViews[i]);
    }
    for (uint32_t i = 6; i < mLightImages.size(); ++i) {
        CreateImageView(mLightImages[i], mRenderContext->mFormat, VK_IMAGE_ASPECT_COLOR_BIT, mLightImageViews[i]);
    }
    for (uint32_t i = 0; i < mLightFrameBuffers.size(); ++i) {
        CreateFrameBuffer(mLightCameraRenderPass, mLightFrameBuffers[i], mLightImageViews[i+6], mLightImageViews[i], mVMapWidth, mVMapHeight);
    }
}

void ArrakisPhotonTracerVulkan::CreateShaderStage(std::string aEmissionShader, VkPipelineShaderStageCreateInfo &aShaderStage)
{
	mShaderManager->Compile(aEmissionShader, aShaderStage, mDevice);
}

void ArrakisPhotonTracerVulkan::CreateImage(uint32_t aWidth, uint32_t aHeight, VkFormat aFormat, VkImageTiling aTiling, VkImageUsageFlags aUsage, VkImage& aImage)
{
    VkResult vResult;

    VkImageCreateInfo vImageInfo = {};
    vImageInfo.sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO;
    vImageInfo.imageType = VK_IMAGE_TYPE_2D;
    vImageInfo.extent.width = aWidth;
    vImageInfo.extent.height = aHeight;
    vImageInfo.extent.depth = 1;
    vImageInfo.mipLevels = 1;
    vImageInfo.arrayLayers = 1;
    vImageInfo.format = aFormat;
    vImageInfo.tiling = aTiling;
    vImageInfo.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
    vImageInfo.usage = aUsage;
    vImageInfo.samples = VK_SAMPLE_COUNT_1_BIT;
    vImageInfo.sharingMode = VK_SHARING_MODE_EXCLUSIVE;

    vResult = vkCreateImage(mDevice, &vImageInfo, nullptr, &aImage);
    assert(vResult == VK_SUCCESS);
}

void ArrakisPhotonTracerVulkan::CreateImageView(VkImage aImage, VkFormat aFormat, VkImageAspectFlags aAspectFlags, VkImageView &aImageView)
{
    VkImageViewCreateInfo vViewInfo = {};
    vViewInfo.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
    vViewInfo.image = aImage;
    vViewInfo.viewType = VK_IMAGE_VIEW_TYPE_2D;
    vViewInfo.format = aFormat;
    vViewInfo.subresourceRange.aspectMask = aAspectFlags;
    vViewInfo.subresourceRange.baseMipLevel = 0;
    vViewInfo.subresourceRange.levelCount = 1;
    vViewInfo.subresourceRange.baseArrayLayer = 0;
    vViewInfo.subresourceRange.layerCount = 1;

    VkResult vResult = vkCreateImageView(mDevice, &vViewInfo, nullptr, &aImageView);
    assert(vResult == VK_SUCCESS);
}

void ArrakisPhotonTracerVulkan::CreateFrameBuffer(VkRenderPass &aRenderPass, VkFramebuffer &aFrameBuffer, VkImageView &aColorView, VkImageView &aDepthView, uint32_t aWidth, uint32_t aHeight)
{
    VkResult U_ASSERT_ONLY vResult;

    std::array<VkImageView, 2> vAttachments = {aColorView, aDepthView};

    VkFramebufferCreateInfo vFrameBufferInfo = {};
    vFrameBufferInfo.sType = VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO;
    vFrameBufferInfo.renderPass = aRenderPass;
    vFrameBufferInfo.attachmentCount = vAttachments.size();
    vFrameBufferInfo.pAttachments = vAttachments.data();
    vFrameBufferInfo.width = aWidth;
    vFrameBufferInfo.height = aHeight;
    vFrameBufferInfo.layers = 1;

    vResult = vkCreateFramebuffer(mDevice, &vFrameBufferInfo, nullptr, &aFrameBuffer);
    assert(vResult == VK_SUCCESS);
}

void ArrakisPhotonTracerVulkan::SetVertexInfo(const VkDeviceSize &aVertexbufferOffset, VkBuffer &aVertexBuffer, VkBuffer &aIndexBuffer, const VkIndexType &aIndexType)
{
    mVertexbufferOffset = aVertexbufferOffset;
    mVertexBuffer = &aVertexBuffer;
    mIndexBuffer = &aIndexBuffer;
    mIndexType = aIndexType;
}

void ArrakisPhotonTracerVulkan::SetVertices(uint32_t aIndexCount, uint32_t aInstanceCount, uint32_t aFirstIndex, int32_t aVertexOffset, uint32_t aFirstInstance)
{
    mIndexCount = aIndexCount;
    mInstanceCount = aInstanceCount;
    mFirstIndex = aFirstIndex;
    mVertexOffset = aVertexOffset;
    mFirstInstance = aFirstInstance;
}

void ArrakisPhotonTracerVulkan::RenderVisibilityMap(VkFramebuffer &aFramebuffer)
{
    VkResult U_ASSERT_ONLY vResult;
    //for now use single time command buffers

    VkCommandBufferAllocateInfo vAllocInfo = {};
    vAllocInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
    vAllocInfo.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
    vAllocInfo.commandPool = mGraphicsCommandPool;
    vAllocInfo.commandBufferCount = 1;

    VkCommandBuffer vCommandBuffer;
    vResult = vkAllocateCommandBuffers(mDevice, &vAllocInfo, &vCommandBuffer);
    assert(vResult == VK_SUCCESS);


    /*VkCommandBufferInheritanceInfo vInheritInfo = {};
    vInheritInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_INHERITANCE_INFO;
    vInheritInfo.renderPass = mLightCameraRenderPass;
    vInheritInfo.framebuffer = aFramebuffer;*/

    VkCommandBufferBeginInfo vBeginInfo = {};
    vBeginInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
    vBeginInfo.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT; //VK_COMMAND_BUFFER_USAGE_RENDER_PASS_CONTINUE_BIT;
    //vBeginInfo.pInheritanceInfo = &vInheritInfo;

    vResult = vkBeginCommandBuffer(vCommandBuffer, &vBeginInfo);
    assert(vResult == VK_SUCCESS);

    VkRenderPassBeginInfo vRenderPassBeginInfo = {};
	vRenderPassBeginInfo.pNext = nullptr;
	vRenderPassBeginInfo.sType = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO;
	vRenderPassBeginInfo.framebuffer = aFramebuffer;
	vRenderPassBeginInfo.renderPass = mLightCameraRenderPass;
	vRenderPassBeginInfo.renderArea.offset.x = 0;
	vRenderPassBeginInfo.renderArea.offset.y = 0;
	vRenderPassBeginInfo.renderArea.extent.width = mVMapWidth;
	vRenderPassBeginInfo.renderArea.extent.height = mVMapHeight;
    std::array<VkClearValue, 2> vClearValues;
    vClearValues[0].color = { 0.0f, 0.1f, 0.2f, 1.0f };
    vClearValues[1].depthStencil = {1.0f, 0};
	vRenderPassBeginInfo.clearValueCount = vClearValues.size();
    vRenderPassBeginInfo.pClearValues = vClearValues.data();

	vkCmdBeginRenderPass(vCommandBuffer, &vRenderPassBeginInfo, VK_SUBPASS_CONTENTS_INLINE);


    VkViewport vViewport;
    vViewport.x = 0;
    vViewport.y = 0;
    vViewport.width = mVMapWidth;
    vViewport.height = mVMapHeight;
    vViewport.minDepth = 0;
    vViewport.maxDepth = 1.0;

    VkRect2D vScissor;
    vScissor.offset.x = 0;
    vScissor.offset.y = 0;
    vScissor.extent.width = mVMapWidth;
    vScissor.extent.height = mVMapHeight;

    vkCmdSetViewport(vCommandBuffer, 0, 1, &vViewport);
    vkCmdSetScissor(vCommandBuffer, 0, 1, &vScissor);

    vkCmdBindPipeline(vCommandBuffer, VK_PIPELINE_BIND_POINT_GRAPHICS, mVisibilityMapPipeline);
    std::vector<uint32_t> vDynamicOffsets(NUM_BLOCKS_VISMAP, 0);
    vkCmdBindDescriptorSets(vCommandBuffer, VK_PIPELINE_BIND_POINT_GRAPHICS, mVisibilityMapPipelineLayout, 0, 1, &mVisibilityMapDescriptorSet, vDynamicOffsets.size(), vDynamicOffsets.data());

    vkCmdBindVertexBuffers(vCommandBuffer, 0, 1, mVertexBuffer, &mVertexbufferOffset);
    vkCmdBindIndexBuffer(vCommandBuffer, *mIndexBuffer, 0, mIndexType);

    vkCmdDrawIndexed(vCommandBuffer, mIndexCount, mInstanceCount, mFirstIndex, mVertexOffset, mFirstInstance);

    vkCmdEndRenderPass(vCommandBuffer);
    vResult = vkEndCommandBuffer(vCommandBuffer);
    assert(vResult == VK_SUCCESS);


    VkSubmitInfo vSubmitInfo = {};
    vSubmitInfo.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
    vSubmitInfo.commandBufferCount = 1;
    vSubmitInfo.pCommandBuffers = &vCommandBuffer;

    vResult = vkQueueWaitIdle(mGraphicsQueue);
    assert(vResult == VK_SUCCESS);
    vResult = vkQueueSubmit(mGraphicsQueue, 1, &vSubmitInfo, VK_NULL_HANDLE);
    assert(vResult == VK_SUCCESS);
    vResult = vkQueueWaitIdle(mGraphicsQueue);
    assert(vResult == VK_SUCCESS);

    vkFreeCommandBuffers(mDevice, mGraphicsCommandPool, 1, &vCommandBuffer);
}

glm::vec3 ArrakisPhotonTracerVulkan::GetLightDirection(const ArrakisLightManager::PointLight &aLight) const
{
    return glm::normalize(glm::vec3(0, 0, 1)); //for later optimization; looking at the object will reduce render time
}

void ArrakisPhotonTracerVulkan::CreateRenderPass(VkRenderPass &aRenderPass)
{

    VkResult U_ASSERT_ONLY vResult;


    VkAttachmentDescription vAttachment = {};
    vAttachment.format = mRenderContext->mFormat;
    vAttachment.samples = VK_SAMPLE_COUNT_1_BIT;
    vAttachment.loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR;
    vAttachment.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
    vAttachment.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
    vAttachment.finalLayout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;

    VkAttachmentReference vAttachmentRef = {};
    vAttachmentRef.attachment = 0;
    vAttachmentRef.layout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;


    VkAttachmentDescription vDepthAttachment = {};
    vDepthAttachment.format = mRenderContext->FindDepthFormat();
    vDepthAttachment.samples = VK_SAMPLE_COUNT_1_BIT;
    vDepthAttachment.loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR;
    vDepthAttachment.storeOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;
    vDepthAttachment.stencilLoadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE;
    vDepthAttachment.stencilStoreOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;
    vDepthAttachment.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
    vDepthAttachment.finalLayout = VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL;

    VkAttachmentReference vDepthAttachmentRef = {};
    vDepthAttachmentRef.attachment = 1;
    vDepthAttachmentRef.layout = VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL;


    VkSubpassDescription vSubPass = {};
    vSubPass.pipelineBindPoint = VK_PIPELINE_BIND_POINT_GRAPHICS;
    vSubPass.colorAttachmentCount = 1;
    vSubPass.pColorAttachments = &vAttachmentRef;
    vSubPass.pDepthStencilAttachment = &vDepthAttachmentRef;

    std::array<VkAttachmentDescription, 2> vAttachments = {vAttachment, vDepthAttachment};

    VkRenderPassCreateInfo vRenderPassInfo = {};
    vRenderPassInfo.sType = VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO;
    vRenderPassInfo.attachmentCount = vAttachments.size();
    vRenderPassInfo.pAttachments = vAttachments.data();
    vRenderPassInfo.subpassCount = 1;
    vRenderPassInfo.pSubpasses = &vSubPass;
    vRenderPassInfo.dependencyCount = 0; //static_cast<uint32_t>(vSubPassDependencies.size());
    //vRenderPassInfo.pDependencies = vSubPassDependencies.data();

    vResult = vkCreateRenderPass(mDevice, &vRenderPassInfo, nullptr, &aRenderPass);
    assert(vResult == VK_SUCCESS);
}

void ArrakisPhotonTracerVulkan::MakeDescriptorWriteInfo(uint32_t aBinding, VkBuffer aBuffer, VkDescriptorSet aDescriptorSet, VkDescriptorBufferInfo &aDescriptorBufferInfo, VkWriteDescriptorSet &aWriteDescriptorSet) const
{
    aDescriptorBufferInfo.buffer = aBuffer;
    aDescriptorBufferInfo.offset = 0;
    aDescriptorBufferInfo.range = VK_WHOLE_SIZE;

    aWriteDescriptorSet.sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
    aWriteDescriptorSet.dstSet = aDescriptorSet;
    aWriteDescriptorSet.dstBinding = aBinding;
    aWriteDescriptorSet.dstArrayElement = 0;
    aWriteDescriptorSet.descriptorCount = 1;
    aWriteDescriptorSet.descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER_DYNAMIC;
    aWriteDescriptorSet.pBufferInfo = &aDescriptorBufferInfo;
}

void ArrakisPhotonTracerVulkan::CreateImageMemory(const std::vector<VkMemoryPropertyFlags>& aMemoryFlags, const std::vector<VkImage> &aImages, std::vector<VkDeviceSize> &aOffsets, VkDeviceMemory &aMemory)
{   
    VkResult U_ASSERT_ONLY vResult;


    std::vector<VkMemoryRequirements> vMemReqs(aImages.size());
    for (uint32_t i = 0; i < aImages.size(); ++i) {
        vkGetImageMemoryRequirements(mDevice, aImages[i], &vMemReqs[i]);    
    }

    aOffsets[0] = 0;
    for (uint32_t i = 1; i < aOffsets.size(); ++i) {
        aOffsets[i] = aOffsets[i-1] + vMemReqs[i-1].size + (vMemReqs[i].alignment - (vMemReqs[i-1].size % vMemReqs[i].alignment));
    }

    VkMemoryAllocateInfo vMemoryInfo = {};
    vMemoryInfo.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
    vMemoryInfo.allocationSize = aOffsets[aOffsets.size()-1] + vMemReqs[vMemReqs.size()-1].size;

    bool vMemoryFound = false;

    uint32_t vMemoryTypes = vMemReqs[0].memoryTypeBits;
    for (uint32_t i = 1; i < vMemReqs.size(); ++i) vMemoryTypes &= vMemReqs[i].memoryTypeBits;
    for (uint32_t vIndex = 0; vIndex < aMemoryFlags.size(); vIndex++) {
        if ((vMemoryTypes & (1 << vIndex)) &&
            (aMemoryFlags[vIndex] & VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT) &&
            (aMemoryFlags[vIndex] & VK_MEMORY_PROPERTY_HOST_COHERENT_BIT)) {
            vMemoryFound = true;
            vMemoryInfo.memoryTypeIndex = vIndex;
            break;
        }
    }
    assert(vMemoryFound);

    vResult = vkAllocateMemory(mDevice, &vMemoryInfo, nullptr, &aMemory);
    assert(vResult == VK_SUCCESS);

    for (uint32_t i = 0; i < aImages.size(); ++i) {
        vResult = vkBindImageMemory(mDevice, aImages[i], aMemory, aOffsets[i]);
        assert(vResult == VK_SUCCESS);
    }
}


void ArrakisPhotonTracerVulkan::CreateBufferMemory(const std::vector<VkMemoryPropertyFlags>& aMemoryFlags, const std::vector<VkBuffer> &aBuffers, const std::vector<VkDeviceSize*> &aOffsets)
{
    VkResult U_ASSERT_ONLY vResult;


    std::vector<VkMemoryRequirements> vMemReqs(aBuffers.size());
    for (uint32_t i = 0; i < aBuffers.size(); ++i) {
        vkGetBufferMemoryRequirements(mDevice, aBuffers[i], &vMemReqs[i]);    
    }

    *aOffsets[0] = 0;
    for (uint32_t i = 1; i < aOffsets.size(); ++i) {
        *aOffsets[i] = *aOffsets[i-1] + vMemReqs[i-1].size + (vMemReqs[i].alignment - (vMemReqs[i-1].size % vMemReqs[i].alignment));
    }

    VkMemoryAllocateInfo vMemoryInfo = {};
    vMemoryInfo.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
    vMemoryInfo.allocationSize = *aOffsets[aOffsets.size()-1] + vMemReqs[vMemReqs.size()-1].size;

    bool vMemoryFound = false;

    uint32_t vMemoryTypes = vMemReqs[0].memoryTypeBits;
    for (uint32_t i = 1; i < vMemReqs.size(); ++i) vMemoryTypes &= vMemReqs[i].memoryTypeBits;
    for (uint32_t vIndex = 0; vIndex < aMemoryFlags.size(); vIndex++) {
        if ((vMemoryTypes & (1 << vIndex)) &&
            (aMemoryFlags[vIndex] & VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT) &&
            (aMemoryFlags[vIndex] & VK_MEMORY_PROPERTY_HOST_COHERENT_BIT)) {
            vMemoryFound = true;
            vMemoryInfo.memoryTypeIndex = vIndex;
            break;
        }
    }
    assert(vMemoryFound);

    vResult = vkAllocateMemory(mDevice, &vMemoryInfo, nullptr, &mMemory);
    assert(vResult == VK_SUCCESS);

    for (uint32_t i = 0; i < aBuffers.size(); ++i) {
        vResult = vkBindBufferMemory(mDevice, aBuffers[i], mMemory, *aOffsets[i]);
        assert(vResult == VK_SUCCESS);
    }
}

void ArrakisPhotonTracerVulkan::CreateBuffer(VkBuffer &aBuffer, VkDeviceSize aSize)
{
    VkResult U_ASSERT_ONLY vResult;

    VkBufferCreateInfo vBufferInfo = {};
    vBufferInfo.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
    vBufferInfo.size = aSize;
    vBufferInfo.usage = VK_BUFFER_USAGE_STORAGE_BUFFER_BIT;
    vBufferInfo.sharingMode = VK_SHARING_MODE_EXCLUSIVE;

    vResult = vkCreateBuffer(mDevice, &vBufferInfo, nullptr, &aBuffer);
    assert(vResult == VK_SUCCESS);
}

void ArrakisPhotonTracerVulkan::CreateDescriptorSet(VkDescriptorSet &aDescriptorSet, VkDescriptorSetLayout &aDescriptorSetLayout, uint32_t aDescriptorScount)
{
    VkResult U_ASSERT_ONLY vResult;

    VkDescriptorSetAllocateInfo vSetInfo = {};
    vSetInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO;
    vSetInfo.descriptorPool = mDescriptorPool;
    vSetInfo.descriptorSetCount = aDescriptorScount;
    vSetInfo.pSetLayouts = &aDescriptorSetLayout;

    vResult = vkAllocateDescriptorSets(mDevice, &vSetInfo, &aDescriptorSet);
    assert(vResult == VK_SUCCESS);
}

void ArrakisPhotonTracerVulkan::CreateDescriptorPool()
{
    VkResult U_ASSERT_ONLY vResult;

    VkDescriptorPoolSize vDescriptorPoolSize = {};
    vDescriptorPoolSize.type = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER_DYNAMIC;
    vDescriptorPoolSize.descriptorCount = NUM_BLOCKS_EMIT+NUM_BLOCKS_TRACE + NUM_BLOCKS_VISMAP + NUM_BLOCKS_VMBUILDER+NUM_BLOCKS_LIGHTMAP;

    VkDescriptorPoolCreateInfo vDescriptorPoolInfo = {};
    vDescriptorPoolInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO;
    vDescriptorPoolInfo.maxSets = NUM_BLOCKS_EMIT+NUM_BLOCKS_TRACE + NUM_BLOCKS_VISMAP + NUM_BLOCKS_VMBUILDER+NUM_BLOCKS_LIGHTMAP;
    vDescriptorPoolInfo.poolSizeCount = 1;
    vDescriptorPoolInfo.pPoolSizes = &vDescriptorPoolSize;

    vResult = vkCreateDescriptorPool(mDevice, &vDescriptorPoolInfo, nullptr, &mDescriptorPool);
    assert(vResult == VK_SUCCESS);
}

void ArrakisPhotonTracerVulkan::CreateDescriptorSetLayout(VkDescriptorSetLayout &aDescriptorSetLayout, const std::vector<uint32_t> &aDescriptorCounts, const std::vector<VkShaderStageFlags> &aStageFlags)
{
     VkResult U_ASSERT_ONLY vResult;

    std::vector<VkDescriptorSetLayoutBinding> vBidings(aDescriptorCounts.size());
    for (uint32_t i = 0; i < aDescriptorCounts.size(); ++i) {
        VkDescriptorSetLayoutBinding &vLayoutBindings = vBidings[i];
        vLayoutBindings.binding = i;
        vLayoutBindings.descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER_DYNAMIC;
        vLayoutBindings.descriptorCount = aDescriptorCounts[i];
        vLayoutBindings.stageFlags = aStageFlags[i];
    }


    VkDescriptorSetLayoutCreateInfo vLayoutInfo = {};
    vLayoutInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO;
    vLayoutInfo.bindingCount = vBidings.size();
    vLayoutInfo.pBindings = vBidings.data();

    vResult = vkCreateDescriptorSetLayout(mDevice, &vLayoutInfo, nullptr, &aDescriptorSetLayout);
    assert(vResult == VK_SUCCESS);
}

void ArrakisPhotonTracerVulkan::CreateCommandPool() {

    VkResult vResult;

    VkCommandPoolCreateInfo vPoolInfo = {};
    vPoolInfo.sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO;
    vPoolInfo.queueFamilyIndex = mRenderContext->mComputeQueueFamily;

    vResult = vkCreateCommandPool(mDevice, &vPoolInfo, nullptr, &mCommandPool);
    assert(vResult == VK_SUCCESS);

    vPoolInfo = {};
    vPoolInfo.sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO;
    vPoolInfo.queueFamilyIndex = mRenderContext->mGraphicsQueueFamily;

    vResult = vkCreateCommandPool(mDevice, &vPoolInfo, nullptr, &mGraphicsCommandPool);
    assert(vResult == VK_SUCCESS);
}

void ArrakisPhotonTracerVulkan::CreatePipelineLayout(VkPipelineLayout &aPipelineLayout, const std::vector<VkDescriptorSetLayout> &aDescriptorSetLayouts)
{
    VkResult U_ASSERT_ONLY vResult;

    VkPipelineLayoutCreateInfo vPipelineLayoutInfo = {};
    vPipelineLayoutInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
    vPipelineLayoutInfo.setLayoutCount = aDescriptorSetLayouts.size();
    vPipelineLayoutInfo.pSetLayouts = aDescriptorSetLayouts.data();

    vResult = vkCreatePipelineLayout(mDevice, &vPipelineLayoutInfo, nullptr , &aPipelineLayout);
    assert(vResult == VK_SUCCESS);
}

void ArrakisPhotonTracerVulkan::CreatePipeline(VkPipeline &aPipeline, VkPipelineLayout &aPipelineLayout, VkPipelineShaderStageCreateInfo &aShaderStage)
{
    VkResult U_ASSERT_ONLY vResult;

    VkComputePipelineCreateInfo vPipelineInfo = {};
    vPipelineInfo.sType = VK_STRUCTURE_TYPE_COMPUTE_PIPELINE_CREATE_INFO;
    vPipelineInfo.stage = aShaderStage;
    vPipelineInfo.layout = aPipelineLayout;

    vResult = vkCreateComputePipelines(mDevice, VK_NULL_HANDLE, 1, &vPipelineInfo, VK_NULL_HANDLE, &aPipeline);
    assert(vResult == VK_SUCCESS);
}

void ArrakisPhotonTracerVulkan::CreateGraphicsPipeline(VkPipeline &aPipeline, VkPipelineLayout &aPipelineLayout, VkRenderPass &aRenderPass, const std::vector<VkPipelineShaderStageCreateInfo> &aShaderStages, const VkPipelineVertexInputStateCreateInfo &aVertexInputInfo, const VkPipelineInputAssemblyStateCreateInfo &aInputAssemblyInfo)
{
    VkResult U_ASSERT_ONLY vResult;

    VkPipelineViewportStateCreateInfo vViewPortInfo = {};
	vViewPortInfo.pNext = nullptr;
	vViewPortInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO;
	vViewPortInfo.viewportCount = 1;
	vViewPortInfo.scissorCount = 1;

	VkPipelineRasterizationStateCreateInfo vRasterInfo = {};
    vRasterInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO;
    vRasterInfo.depthClampEnable = false;
    vRasterInfo.rasterizerDiscardEnable = false;
    vRasterInfo.polygonMode = VK_POLYGON_MODE_FILL;
    vRasterInfo.cullMode = VK_CULL_MODE_NONE;
    vRasterInfo.frontFace = VK_FRONT_FACE_COUNTER_CLOCKWISE;
    vRasterInfo.depthBiasEnable = false;
    vRasterInfo.lineWidth = 1.0f;

    VkPipelineMultisampleStateCreateInfo vMultisampleInfo = {};
    vMultisampleInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO;
    vMultisampleInfo.rasterizationSamples = VK_SAMPLE_COUNT_1_BIT;
    vMultisampleInfo.sampleShadingEnable = false;
    vMultisampleInfo.pSampleMask = nullptr;
    vMultisampleInfo.alphaToCoverageEnable = false;
    vMultisampleInfo.alphaToOneEnable = false;

    VkPipelineDepthStencilStateCreateInfo vDepthStencil = {};
    vDepthStencil.sType = VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO;
    vDepthStencil.depthTestEnable = VK_TRUE;
    vDepthStencil.depthWriteEnable = VK_TRUE;
    vDepthStencil.depthCompareOp = VK_COMPARE_OP_LESS;
    vDepthStencil.depthBoundsTestEnable = VK_FALSE;
    vDepthStencil.stencilTestEnable = VK_FALSE;

    VkPipelineColorBlendAttachmentState vColorBlendAttachment = {};
	/*vColorBlendAttachment.blendEnable = VK_TRUE;
	vColorBlendAttachment.srcAlphaBlendFactor = VK_BLEND_FACTOR_SRC_ALPHA;
	vColorBlendAttachment.dstAlphaBlendFactor = VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;
	vColorBlendAttachment.alphaBlendOp = VK_BLEND_OP_ADD;
	vColorBlendAttachment.colorBlendOp = VK_BLEND_OP_ADD;
	vColorBlendAttachment.srcColorBlendFactor = VK_BLEND_FACTOR_SRC_ALPHA;
	vColorBlendAttachment.dstColorBlendFactor = VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;
	vColorBlendAttachment.colorWriteMask = 0xF;*/
    vColorBlendAttachment.blendEnable = true;
    vColorBlendAttachment.srcColorBlendFactor = VK_BLEND_FACTOR_SRC_ALPHA;
    vColorBlendAttachment.dstColorBlendFactor = VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;
    vColorBlendAttachment.colorBlendOp = VK_BLEND_OP_ADD;
    vColorBlendAttachment.srcAlphaBlendFactor = VK_BLEND_FACTOR_ONE;
    vColorBlendAttachment.dstAlphaBlendFactor = VK_BLEND_FACTOR_ZERO;
    vColorBlendAttachment.alphaBlendOp = VK_BLEND_OP_ADD;
    vColorBlendAttachment.colorWriteMask = VK_COLOR_COMPONENT_R_BIT |
                                        VK_COLOR_COMPONENT_G_BIT |
                                        VK_COLOR_COMPONENT_B_BIT |
                                        VK_COLOR_COMPONENT_A_BIT;

	VkPipelineColorBlendStateCreateInfo vColorBlendInfo = {};
	vColorBlendInfo.pNext = nullptr;
	vColorBlendInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO;
	vColorBlendInfo.attachmentCount = 1;
	vColorBlendInfo.pAttachments = &vColorBlendAttachment;

    std::array<VkDynamicState, 2> vDynamicStates = { VK_DYNAMIC_STATE_VIEWPORT, VK_DYNAMIC_STATE_SCISSOR };

    struct VkPipelineDynamicStateCreateInfo vDynamicInfo = {};
    vDynamicInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO;
    vDynamicInfo.dynamicStateCount = static_cast<uint32_t>(vDynamicStates.size());
    vDynamicInfo.pDynamicStates = vDynamicStates.data();

    VkGraphicsPipelineCreateInfo vPipelineInfo = {};
	vPipelineInfo.pNext = nullptr;
	vPipelineInfo.sType = VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO;
	vPipelineInfo.stageCount = aShaderStages.size();
	vPipelineInfo.pStages = aShaderStages.data();
	vPipelineInfo.pVertexInputState = &aVertexInputInfo;
	vPipelineInfo.pInputAssemblyState = &aInputAssemblyInfo;
	vPipelineInfo.pViewportState = &vViewPortInfo;
	vPipelineInfo.pRasterizationState = &vRasterInfo;
	vPipelineInfo.pMultisampleState = &vMultisampleInfo;
	vPipelineInfo.pDepthStencilState = &vDepthStencil;
	vPipelineInfo.pColorBlendState = &vColorBlendInfo;
	vPipelineInfo.pDynamicState = &vDynamicInfo;
	vPipelineInfo.renderPass = aRenderPass;
	vPipelineInfo.layout = aPipelineLayout;

	vResult = vkCreateGraphicsPipelines(mDevice, VK_NULL_HANDLE, 1, &vPipelineInfo, nullptr, &aPipeline);
	assert(vResult == VK_SUCCESS);
}

void ArrakisPhotonTracerVulkan::RunCumputeShader(VkPipeline &aPipeline, VkPipelineLayout &aPipelineLayout, VkDescriptorSet &aDescriptorSet, uint32_t aWorkgroupX, uint32_t aWorkgroupY, uint32_t aWorkgroupZ, uint32_t aNumblocks)
{
    VkResult U_ASSERT_ONLY vResult;
    //for now use single time command buffers

    VkCommandBufferAllocateInfo vAllocInfo = {};
    vAllocInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
    vAllocInfo.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
    vAllocInfo.commandPool = mCommandPool;
    vAllocInfo.commandBufferCount = 1;

    VkCommandBuffer vCommandBuffer;
    vResult = vkAllocateCommandBuffers(mDevice, &vAllocInfo, &vCommandBuffer);
    assert(vResult == VK_SUCCESS);

    VkCommandBufferBeginInfo vBeginInfo = {};
    vBeginInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
    vBeginInfo.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;

    vResult = vkBeginCommandBuffer(vCommandBuffer, &vBeginInfo);
    assert(vResult == VK_SUCCESS);

    vkCmdBindPipeline(vCommandBuffer, VK_PIPELINE_BIND_POINT_COMPUTE, aPipeline);

    std::vector<uint32_t> vDynamicOffsets(aNumblocks, 0);

    vkCmdBindDescriptorSets(vCommandBuffer, VK_PIPELINE_BIND_POINT_COMPUTE, aPipelineLayout, 0, 1, &aDescriptorSet, vDynamicOffsets.size(), vDynamicOffsets.data());

	vkCmdDispatch(vCommandBuffer, aWorkgroupX, aWorkgroupY, aWorkgroupZ);



    vResult = vkEndCommandBuffer(vCommandBuffer);
    assert(vResult == VK_SUCCESS);

    VkSubmitInfo vSubmitInfo = {};
    vSubmitInfo.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
    vSubmitInfo.commandBufferCount = 1;
    vSubmitInfo.pCommandBuffers = &vCommandBuffer;

    vResult = vkQueueWaitIdle(mComputeQueue);
    assert(vResult == VK_SUCCESS);
    vResult = vkQueueSubmit(mComputeQueue, 1, &vSubmitInfo, VK_NULL_HANDLE);
    assert(vResult == VK_SUCCESS);
    vResult = vkQueueWaitIdle(mComputeQueue);
    assert(vResult == VK_SUCCESS);

    vkFreeCommandBuffers(mDevice, mCommandPool, 1, &vCommandBuffer);
}

ArrakisPhotonTracerVulkan::~ArrakisPhotonTracerVulkan()
{
    //Destroy vulkan objects
}

void ArrakisPhotonTracerVulkan::BuildBalanced3DTree(uint32_t aNumPhotons)
{
    VkResult U_ASSERT_ONLY vResult;

    std::vector<TraceData> vBuffer;
    uint32_t vInvalidPhotons = 0;
    glm::vec3 vEnergy(0,0,0);
    vBuffer.resize(aNumPhotons);
    ArrakisPhotonTracer::TraceData *vBufferData;
    uint8_t *vTraceBuffer;
    vResult = vkMapMemory(mDevice, mMemory, mTraceMemOffset, mTraceSize, 0, reinterpret_cast<void **>(&vTraceBuffer));
    glm::ivec4 &vTraceData = *reinterpret_cast<glm::ivec4*>(vTraceBuffer);
    vBufferData = reinterpret_cast<ArrakisPhotonTracer::TraceData*>(vTraceBuffer + sizeof(glm::ivec4));
    assert(vResult == VK_SUCCESS);
    uint32_t vFront = 0;
    uint32_t vBack = vBuffer.size();
    for (int i = 0; i < aNumPhotons; ++i) {
        //vBuffer[i] = vBufferData[i];
        if (length(vBufferData[i].direction) < 0.1f) {
            vInvalidPhotons++;     // == 0
            vBack--;
            vBuffer[vBack] = vBufferData[i];
        } else {
            vBuffer[vFront] = vBufferData[i];
            vFront++;
        }
        vEnergy += glm::vec3(vBufferData[i].energy);
        //vBufferData++;
    }
    assert(vFront == vBack);
    uint32_t vSurface = vFront;
    for (uint32_t i = 0; i < vSurface; ++i) if (vBuffer[i].surface == glm::vec4(0)) std::swap(vBuffer[i--], vBuffer[--vSurface]); //volume

    float inf = std::numeric_limits<float>::infinity();
    BuildBalanced3DTree(vBuffer, 0, vSurface, glm::vec3(-inf), glm::vec3(inf));           //surface photons
    BuildBalanced3DTree(vBuffer, vSurface, vFront, glm::vec3(-inf), glm::vec3(inf));           //volume photons
    for (int i = 0; i < aNumPhotons; ++i) {
        //UnLoopTree(vBuffer, i);             //UnLoopTree only modifies values with indices: [i,aNumPhotons)
        vBufferData[i] = vBuffer[i];
    }
    vTraceData.x = 0;           //surface index
    vTraceData.y = vSurface;    //volume index
    vkUnmapMemory(mDevice, mMemory);
    std::cout<<"Invalid photons: "<<vInvalidPhotons<<"/"<< aNumPhotons<<" ("<<(100*vInvalidPhotons/ aNumPhotons)<<"%)"<<std::endl;
    std::cout<<"Total energy: "<<vEnergy.x<<" "<<vEnergy.y<<" "<<vEnergy.z<<std::endl;
}

int32_t ArrakisPhotonTracerVulkan::UnLoopTree(std::vector<TraceData> &aBuffer, int32_t aIndex)            //resolve the parent->children->parent loops
{
    if (aIndex < 0) return aIndex;
	if (aBuffer[aIndex].data.z < aIndex) {                       //Tree is serialized in Pre-order; a < b -> a is parent of or left from b
		aBuffer[aIndex].data.z = UnLoopTree(aBuffer, aBuffer[aIndex].data.z);
	}
	return aBuffer[aIndex].data.z;
}

void ArrakisPhotonTracerVulkan::BuildBalanced3DTree(std::vector<TraceData> &aBuffer, uint32_t aBegin, uint32_t aEnd, const glm::vec3 &domainMin, const glm::vec3 &domainMax) const          //Pre-order!!!
{
    if (aBegin == aEnd) return; //0 items
    //std::cout<<aBegin<<": "<<domainMin.x<<","<<domainMin.y<<","<<domainMin.z<<" - "<<domainMax.x<<","<<domainMax.y<<","<<domainMax.z<<std::endl;
    if (aBegin+1 == aEnd) { //1 item
        aBuffer[aBegin].data.y = -1;    //left child
        aBuffer[aBegin].data.z = -1;    //right child
        aBuffer[aBegin].data.w = 0;     //space partitioning
        aBuffer[aBegin].domainMin = glm::vec4(domainMin,0);
        aBuffer[aBegin].domainMax = glm::vec4(domainMax,0);
        return;
    }
    glm::vec3 vMin(aBuffer[aBegin].position);
    glm::vec3 vMax(aBuffer[aBegin].position);
    for (uint32_t i = aBegin+1; i < aEnd; ++i) {
        vMin = glm::vec3(std::min(aBuffer[i].position.x, vMin.x), std::min(aBuffer[i].position.y, vMin.y), std::min(aBuffer[i].position.y, vMin.y));
        vMax = glm::vec3(std::max(aBuffer[i].position.x, vMax.x), std::max(aBuffer[i].position.y, vMax.y), std::max(aBuffer[i].position.y, vMax.y));
    }
    glm::vec3 vDiff = vMax - vMin;

    glm::vec3 leftDomainMin, leftDomainMax;
    glm::vec3 rightDomainMin, rightDomainMax;
    leftDomainMin = rightDomainMin = domainMin;
    leftDomainMax = rightDomainMax = domainMax;

    int32_t vPartition = 0;
    if (vDiff.x > std::max(vDiff.y, vDiff.z)) {
        vPartition = 0;
        std::sort(aBuffer.begin()+aBegin, aBuffer.begin()+aEnd, [](const TraceData &lhs, const TraceData &rhs) -> bool
        {
            return lhs.position.x < rhs.position.x;
        });
    } else if (vDiff.y > std::max(vDiff.x, vDiff.z)) {
        vPartition = 1;
        std::sort(aBuffer.begin()+aBegin, aBuffer.begin()+aEnd, [](const TraceData &lhs, const TraceData &rhs) -> bool
        {
            return lhs.position.y < rhs.position.y;
        });
    } else {//if (vDiff.z >= std::max(vDiff.y, vDiff.x)) {
        vPartition = 2;
        std::sort(aBuffer.begin()+aBegin, aBuffer.begin()+aEnd, [](const TraceData &lhs, const TraceData &rhs) -> bool
        {
            return lhs.position.z < rhs.position.z;
        });
    }
    //for (int i = aBegin+1; i < aEnd; ++i) if (aBuffer[i-1].position[vPartition] > aBuffer[i].position[vPartition]) std::cout<<"asd"<<std::endl;
    uint32_t vMiddle = (aBegin+aEnd)/2;
    if (aBegin != vMiddle) std::swap(aBuffer[aBegin], aBuffer[vMiddle]);       //Root node will be the first -> Pre-order
    uint32_t vRoot = aBegin;
    aBuffer[vRoot].domainMin = glm::vec4(domainMin,0);
    aBuffer[vRoot].domainMax = glm::vec4(domainMax,0);
    //std::cout<<vPartition<<std::endl;
    leftDomainMax[vPartition] = aBuffer[vRoot].position[vPartition];
    rightDomainMin[vPartition] = aBuffer[vRoot].position[vPartition];
    int32_t vLeft, vRight;
    if (vRoot+1 <= vMiddle) {    //left child
        vLeft = vRoot+1;
        BuildBalanced3DTree(aBuffer, vRoot+1, vMiddle+1, leftDomainMin, leftDomainMax);
    } else vLeft = -1;
    if (vMiddle+1 < aEnd) {    //right child
        vRight = vMiddle+1;
        BuildBalanced3DTree(aBuffer, vMiddle+1, aEnd, rightDomainMin, rightDomainMax);
    } else vRight = -1;

    aBuffer[vRoot].data.w = vPartition;     //space partitioning
    aBuffer[vRoot].data.y = vLeft;
    aBuffer[vRoot].data.z = vRight;
    /*
    aBuffer[vRoot].data.z = -1;     //next is set to -1, the parent will change it
    if (vLeft != -1) aBuffer[vRoot].data.y = vLeft;         //first child from the left
    else if (vRight != -1) aBuffer[vRoot].data.y = vRight;
    else aBuffer[vRoot].data.y = -1;
    if (vLeft != -1) aBuffer[vLeft].data.z = vRight != -1 ? vRight : vRoot;         //first make a link-loop: parent -> children -> ... ->parent
    if (vRight != -1) aBuffer[vRight].data.z = vRoot;*/
}

void ArrakisPhotonTracerVulkan::GetPhotonmapBuffer(VkBuffer &buffer, VkDeviceSize &offset, VkDeviceSize &memsize)
{
    buffer = mTraceBuffer;
    offset = 0;
    memsize = VK_WHOLE_SIZE;
}

void ArrakisPhotonTracerVulkan::GetCacheBuffer(VkBuffer &buffer, VkDeviceSize &offset, VkDeviceSize &memsize)
{
    buffer = mIGBuffer;
    offset = 0;
    memsize = VK_WHOLE_SIZE;
}

void ArrakisPhotonTracerVulkan::BakeLight(uint32_t aCount)
{
    std::cout<<"bake"<<std::endl;
    {
        ArrakisTimer vTimer(ArrakisTimer::TimerData("Write sh positions - temporary", "Tracing photons"));
        WriteIGPositions();
    }
    {
        ArrakisTimer vTimer(ArrakisTimer::TimerData("Baking", "Tracing photons"));
        RunCumputeShader(mLightMapPipeline, mLightMapPipelineLayout, mLightMapDescriptorSet, aCount, 1, 1, NUM_BLOCKS_LIGHTMAP);
    }
}