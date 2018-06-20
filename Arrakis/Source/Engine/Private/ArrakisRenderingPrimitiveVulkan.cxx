#include "ArrakisRenderingPrimitiveVulkan.h"
#include "ArrakisPyramid.h" //for educational use
#include <cassert>
#include <sstream>

#if defined(NDEBUG) && defined(__GNUC__)
#define U_ASSERT_ONLY __attribute__((unused))
#else
#define U_ASSERT_ONLY
#endif


#define PHOTON_COUNT (50000)


ArrakisRenderingPrimitiveVulkan::ArrakisRenderingPrimitiveVulkan(MESH aPrimitive)
    : mMeshManager(aPrimitive),
      mVertexInputBinding(ArrakisRenderingPrimitiveVulkan::VertexInputBinding()),
      mVertexInputAttrs(ArrakisRenderingPrimitiveVulkan::VertexInputAttributes()),
      mVertexInputState(),
      mInputAssemblyState(ArrakisRenderingPrimitiveVulkan::InputAssemblyState()),
      mIndexType(ArrakisRenderingPrimitiveVulkan::IndexType()),
      mVolumeConfig("D:/Models/volumes.json")
{   
    mVertexInputState.sType = VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO;
    mVertexInputState.vertexBindingDescriptionCount = 1;
    mVertexInputState.pVertexBindingDescriptions = &mVertexInputBinding;
    mVertexInputState.vertexAttributeDescriptionCount = static_cast<uint32_t>(mVertexInputAttrs.size());
    mVertexInputState.pVertexAttributeDescriptions = mVertexInputAttrs.data();
    
    ArrakisPyramid<ArrakisRenderingPrimitiveVulkan> vArrakisPyramid(*this);//omg    
}

void ArrakisRenderingPrimitiveVulkan::SetUpScene() {

    //mMaterials.AddMaterial("testmaterial", ArrakisMaterial(false, 0, glm::vec3(10), glm::vec3(0)));
    mMaterials.AddMaterial("solidwhite", ArrakisMaterial(true, 0, glm::vec3(1), glm::vec3(0)));
    mMaterials.AddMaterial("transparentgray", ArrakisMaterial(false, 0, glm::vec3(5), glm::vec3(0)));
    mMaterials.AddMaterial("transparentgray_dense", ArrakisMaterial(false, 0, glm::vec3(10), glm::vec3(0)));
    mMaterials.AddMaterial("solid_brown", ArrakisMaterial(true, 0, glm::vec3(0.2,0.1,0.04), glm::vec3(0)));

    mMaterials.AddMaterial("solidred", ArrakisMaterial(true, 0, glm::vec3(1,0,0), glm::vec3(0)));
    mMaterials.AddMaterial("solidgreen", ArrakisMaterial(true, 0, glm::vec3(0,1,0), glm::vec3(0)));

    mMeshManager.Clear();
    mMeshManager.GenerateBoundingBox(50, glm::vec3(0.7f));
    mMeshManager.GenerateCornellBox(glm::vec3(1.05f), glm::vec3(0.5f), mMaterials.GetIndex("solidwhite"), mMaterials.GetIndex("solidred"), mMaterials.GetIndex("solidgreen"));
    //mMeshManager.GeneratePhotons(PHOTON_COUNT);
    std::cout<<"Loading volume"<<std::endl;
    //mVolumeData.LoadEmpty(glm::uvec3(32,32,32));
    //for (int32_t x = 9; x < 23; ++x) for (int32_t y = 9; y < 23; ++y) for (int32_t z = 9; z < 23; ++z)
    //    mVolumeData.SetVoxel(1, glm::uvec3(x,y,z));
    //mVolumeData.SetVoxel(1, glm::uvec3(16,16,16));
    //mVolumeData.LoadTest();
    //mVolumeData.LoadBunny();
    //mVolumeData.Load(mVolumeConfig, "fuel");
    mVolumeData.Load(mVolumeConfig, "carp");
    mVolumeData.SetDimensions(glm::uvec3(512,512,512));
    //mVolumeData.LoadFromFile("D:/Models/CT Angiogram/Data/", "D:/Models/CT Angiogram/Data/angiogram.txt");
    //mVolumeData.LoadFromFolder("D:/Models/Softneta/Anonymized20171129/series-000000");
    //mVolumeData.LoadFromFolder("D:/Models/CT Angiogram/Data/DICOM/PA0/ST0/SE1");
    //mVolumeData.LoadTest(glm::uvec3(32, 32, 32));
    //mVolumeData.Load("D:/Models/Generated/ctaSE1");
    //mVolumeData.Rescale(glm::uvec3(256));
    //mVolumeData.Save("D:/Models/Generated/ctaSE1");
    //mVolumeData.Load("D:/Models/Generated/ctaSE1");
    //mLightManager.LoadTestSceneLighting();
    //mVolumeData.Load("D:/Models/Generated/small_series-000000");
    //mVolumeData.Map([](ArrakisVolumeData::Density x) { x=24.0f*(x - 0.4f); return exp(x)/(exp(x)+1.0f);});

    /*mVolumeData.MapCoordinate([this](ArrakisVolumeData::Density f, int32_t x, int32_t y, int32_t z) -> ArrakisVolumeData::Density {
        if (f == 0) return f;
        int around = 0;
        for (int xi = -1; xi <= 1; ++xi) {
            for (int yi = -1; yi <= 1; ++yi){
                for (int zi = -1; zi <= 1; ++zi) {
                    if (xi+x >= 0 && xi+x < mVolumeData.GetDimensions().x &&
                        yi+y >= 0 && yi+y < mVolumeData.GetDimensions().y &&
                        zi+z >= 0 && zi+z < mVolumeData.GetDimensions().z &&
                        !(xi == 0 && yi == 0 && zi == 0))
                            around += mVolumeData.at(x+xi,y+yi,z+zi) > 0.1 ? 1 : 0;
                }
            }
        }
        around = 26;
        if (around == 26) return 10*f;
        else return 0.2f * f;
    });*/
    /*mVolumeData.MapCoordinate([this](ArrakisVolumeData::Density f, int32_t x, int32_t y, int32_t z) -> ArrakisVolumeData::Density {
        return f*0.1f;
    });*/
    ArrakisVolumeData::TransferFunction vTransfer(0.01f);
    vTransfer.mMaterials[0] = mMaterials.GetIndex("transparentgray");
    //vTransfer.mMaterials[0.2f] = mMaterials.GetIndex("transparentgray");
    //vTransfer.mMaterials[10] = mMaterials.GetIndex("transparentgray_dense");
    std::cout<<"Generating volume hierarchi"<<std::endl;
    mVolumeData.GenerateNTree(vTransfer, 0.01);
    std::cout<<"Voxels: "<<mVolumeData.VoxelCount()<<" / "<<mVolumeData.GetDimensions().x*mVolumeData.GetDimensions().y*mVolumeData.GetDimensions().z<<std::endl;
    std::cout<<"Volume depth: "<<mVolumeData.VolumeDepth()<<std::endl;
    std::cout<<"Inner nodes: "<<mVolumeData.InnerCount()<<std::endl;
    std::cout<<"Leaf nodes: "<<mVolumeData.LeafCount()<<std::endl;


    //mLightManager.LoadLights({ArrakisLightManager::PointLight(glm::vec3(0.5f, 0.5f, -1.5f), 10.0f * glm::vec3(1.f))});
    mLightManager.LoadLights({ArrakisLightManager::PointLight(glm::vec3(0.5, 0.7, -1.5), 10.0f * glm::vec3(1.f))});
    /*mLightManager.LoadLights({
        ArrakisLightManager::PointLight(glm::vec3(-1.0f, 0.1f, -1.0f), 15.0f * glm::vec3(1.f)),
        ArrakisLightManager::PointLight(glm::vec3(1.2f, 0.5f, 3.0f), 4.0f * glm::vec3(1.f))
    });*/


}

const VkPipelineVertexInputStateCreateInfo& ArrakisRenderingPrimitiveVulkan::GetVertexInputState() const
{
    return mVertexInputState;
}

const VkPipelineInputAssemblyStateCreateInfo& ArrakisRenderingPrimitiveVulkan::GetInputAssemblyState() const
{
    return mInputAssemblyState;
}

void ArrakisRenderingPrimitiveVulkan::CommandbufferDraw(VkCommandBuffer aCommandBuffer, ArrakisRenderingPrimitive::PRIMITIVE aMesh)
{
    if (aMesh == ArrakisRenderingPrimitive::PRIMITIVE::PYRAMID)
    {
        const auto &vDraw = mDrawCommands[0]; //hard coded not correct right now
        vkCmdDrawIndexed(aCommandBuffer, vDraw.indexCount, vDraw.instanceCount, vDraw.firstIndex, vDraw.vertexOffset, vDraw.firstInstance);
        mPhotonTracer->SetVertices(vDraw.indexCount, vDraw.instanceCount, vDraw.firstIndex, vDraw.vertexOffset, vDraw.firstInstance);
    }

    if (aMesh == ArrakisRenderingPrimitive::PRIMITIVE::ARRAKIS)
    {
        const auto &vDraw = mDrawCommands[0]; //hard coded not correct right now
        vkCmdDrawIndexed(aCommandBuffer, vDraw.indexCount, vDraw.instanceCount, vDraw.firstIndex, vDraw.vertexOffset, vDraw.firstInstance);
        mPhotonTracer->SetVertices(vDraw.indexCount, vDraw.instanceCount, vDraw.firstIndex, vDraw.vertexOffset, vDraw.firstInstance);
    }
    //std::cout<<"asd"<<std::endl;
    mPhotonTracer->CreatePhotonMap(nullptr);        //no need to copy photons
    //std::cout<<"asd2"<<std::endl;
    //mPhotonTracer->UpdatePhotons(mPhotons, &mMeshManager);
    //std::cout<<"asd3"<<std::endl;
    //UpdateBuffers();
}

VkVertexInputBindingDescription ArrakisRenderingPrimitiveVulkan::VertexInputBinding()
{
    VkVertexInputBindingDescription vVertexInputBinding = {};
    vVertexInputBinding.binding = 0;
    vVertexInputBinding.stride = VertexStride();
    vVertexInputBinding.inputRate = VK_VERTEX_INPUT_RATE_VERTEX;

    return vVertexInputBinding;
}

VkPipelineInputAssemblyStateCreateInfo& ArrakisRenderingPrimitiveVulkan::InputAssemblyState()
{
    VkPipelineInputAssemblyStateCreateInfo vInputAssemblyCreateInfo = {};
    vInputAssemblyCreateInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO;
    vInputAssemblyCreateInfo.topology = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;
    vInputAssemblyCreateInfo.primitiveRestartEnable = false;
    return vInputAssemblyCreateInfo;
}

void ArrakisRenderingPrimitiveVulkan::Build(const std::vector<std::array<float, 6>>& aVertices, const std::vector< std::array<int, 3> >& aFaces)
{
    mMeshManager.GetPrimitives().mPosition.reserve(aVertices.size());
    mMeshManager.GetPrimitives().mNormal.reserve(aVertices.size());
    for (const auto &vVertex : aVertices) {
        mMeshManager.GetPrimitives().mPosition.emplace_back(Position{ vVertex[0], vVertex[1], vVertex[2] });
        mMeshManager.GetPrimitives().mNormal.emplace_back(Normal{ vVertex[3], vVertex[4], vVertex[5] });
    }


    mMeshManager.GetPrimitives().mFace.reserve(aFaces.size());
    for (const auto &vFace : aFaces)
        mMeshManager.GetPrimitives().mFace.emplace_back(Face{ vFace[0], vFace[1], vFace[2] });
}

void ArrakisRenderingPrimitiveVulkan::VertexBufferWrite(uint8_t* aVertexBufferData)
{
    uint8_t *vDst = reinterpret_cast<uint8_t *>(aVertexBufferData);
    for (size_t i = 0; i < mMeshManager.GetPrimitives().mPosition.size(); i++) {
        const Position &vPosition = mMeshManager.GetPrimitives().mPosition[i];
        const Normal &vNormal = mMeshManager.GetPrimitives().mNormal[i];
        const ArrakisRenderingPrimitive::Color &vColor = mMeshManager.GetPrimitives().mColor[i];
        float *vPos = reinterpret_cast<float*>(vDst + 0);
        float *vNorm = reinterpret_cast<float*>(vDst + 3*sizeof(float));
        float *vCol = reinterpret_cast<float*>(vDst + 6*sizeof(float));
        uint32_t *vMat = reinterpret_cast<uint32_t*>(vDst + 9*sizeof(float));
        vPos[0] = vPosition.x;
        vPos[1] = vPosition.y;
        vPos[2] = vPosition.z;
        vNorm[0] = vNormal.x;
        vNorm[1] = vNormal.y;
        vNorm[2] = vNormal.z;
        vCol[0] = vColor.r;
        vCol[1] = vColor.g;
        vCol[2] = vColor.b;
        *vMat = mMeshManager.GetPrimitives().mMaterials[i];
        vDst += VertexStride();
    }
}

void ArrakisRenderingPrimitiveVulkan::IndexBufferWrite(uint8_t* aIndexBufferData)
{
    uint32_t *vDst = reinterpret_cast<uint32_t *>(aIndexBufferData);
    for (const auto &vFace : mMeshManager.GetPrimitives().mFace) {
        vDst[0] = vFace.v0;
        vDst[1] = vFace.v1;
        vDst[2] = vFace.v2;
        vDst += 3;
    }
}

void ArrakisRenderingPrimitiveVulkan::VolumeBufferWrite(uint8_t* aInnerIndexBufferData, uint8_t* aLeafIndexBufferData)
{
    mVolumeData.Write(aInnerIndexBufferData, aLeafIndexBufferData);
}

VkDeviceSize ArrakisRenderingPrimitiveVulkan::InnerVolumeBufferSize() const
{
    VkDeviceSize vSize = mVolumeData.GetInnerBufferSize();
    return vSize;
}

VkDeviceSize ArrakisRenderingPrimitiveVulkan::LeafVolumeBufferSize() const
{
    VkDeviceSize vSize = mVolumeData.GetLeafBufferSize();
    return vSize;
}

void ArrakisRenderingPrimitiveVulkan::LightBufferWrite(uint8_t* aIndexBufferData)
{
    mLightManager.Write(aIndexBufferData);
}

void ArrakisRenderingPrimitiveVulkan::MaterialBufferWrite(uint8_t* aIndexBufferData)
{
    ArrakisMaterial *vMat = reinterpret_cast<ArrakisMaterial*>(aIndexBufferData);
    for (uint32_t i = 0; i < mMaterials.size(); ++i) {
        vMat[i] = mMaterials[i];
        //std::cout<<mMaterials[i].albedo.x<<std::endl;
    }
}

VkDeviceSize ArrakisRenderingPrimitiveVulkan::LightBufferSize() const
{
    VkDeviceSize vSize = mLightManager.GetBufferSize();
    return vSize;
}

VkDeviceSize ArrakisRenderingPrimitiveVulkan::MaterialBufferSize() const
{
    VkDeviceSize vSize = mMaterials.size() * sizeof(ArrakisMaterial);
    return vSize;
}

void ArrakisRenderingPrimitiveVulkan::AllocateResources(VkDevice aDevice, const std::vector<VkMemoryPropertyFlags>& aMemoryFlags, ArrakisRenderContextVulkan::tPtr aRenderContext)
{
    mDevice = aDevice;
    uint32_t vFirstIndex = 0;
    int32_t vVertexOffset = 0;

    VkDrawIndexedIndirectCommand vDraw = {};
    vDraw.indexCount = mMeshManager.GetPrimitives().mFace.size() * 3;
    vDraw.instanceCount = 1;
    vDraw.firstIndex = vFirstIndex;
    vDraw.vertexOffset = vVertexOffset;
    vDraw.firstInstance = 0;

    mDrawCommands.push_back(vDraw);

    VkResult U_ASSERT_ONLY vResult;

    VkBufferCreateInfo vBufferInfo = {};
    vBufferInfo.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
    vBufferInfo.size = VertexBufferSize(); //it should be the parameter
    vBufferInfo.usage = VK_BUFFER_USAGE_VERTEX_BUFFER_BIT;
    vBufferInfo.sharingMode = VK_SHARING_MODE_EXCLUSIVE;
    vResult = vkCreateBuffer(aDevice, &vBufferInfo, nullptr, &mVertexBuffer);
    assert(vResult == VK_SUCCESS);

    vBufferInfo.size = IndexBufferSize(); //it should be the parameter
    vBufferInfo.usage = VK_BUFFER_USAGE_INDEX_BUFFER_BIT;
    vResult = vkCreateBuffer(aDevice, &vBufferInfo, nullptr, &mIndexBuffer);
    assert(vResult == VK_SUCCESS);

    vBufferInfo.size = InnerVolumeBufferSize();
    vBufferInfo.usage = VK_BUFFER_USAGE_STORAGE_BUFFER_BIT;
    vResult = vkCreateBuffer(aDevice, &vBufferInfo, nullptr, &mInnerVolumeBuffer);
    assert(vResult == VK_SUCCESS);

    vBufferInfo.size = LeafVolumeBufferSize();
    vBufferInfo.usage = VK_BUFFER_USAGE_STORAGE_BUFFER_BIT;
    vResult = vkCreateBuffer(aDevice, &vBufferInfo, nullptr, &mLeafVolumeBuffer);
    assert(vResult == VK_SUCCESS);

    vBufferInfo.size = LightBufferSize();
    vBufferInfo.usage = VK_BUFFER_USAGE_STORAGE_BUFFER_BIT;
    vResult = vkCreateBuffer(aDevice, &vBufferInfo, nullptr, &mLightBuffer);
    assert(vResult == VK_SUCCESS);

    vBufferInfo.size = MaterialBufferSize();
    vBufferInfo.usage = VK_BUFFER_USAGE_STORAGE_BUFFER_BIT;
    vResult = vkCreateBuffer(aDevice, &vBufferInfo, nullptr, &mMaterialBuffer);
    assert(vResult == VK_SUCCESS);

    VkMemoryRequirements vVertexBufMemReqs, vIndexBufMemReqs, vInnerVolumeBufMemReqs, vLeafVolumeBufMemReqs, vLightBufMemReqs, vMaterialBufMemReqs;
    vkGetBufferMemoryRequirements(aDevice, mVertexBuffer, &vVertexBufMemReqs);
    vkGetBufferMemoryRequirements(aDevice, mIndexBuffer, &vIndexBufMemReqs);
    vkGetBufferMemoryRequirements(aDevice, mInnerVolumeBuffer, &vInnerVolumeBufMemReqs);
    vkGetBufferMemoryRequirements(aDevice, mLeafVolumeBuffer, &vLeafVolumeBufMemReqs);
    vkGetBufferMemoryRequirements(aDevice, mLightBuffer, &vLightBufMemReqs);
    vkGetBufferMemoryRequirements(aDevice, mMaterialBuffer, &vMaterialBufMemReqs);

    // indices follow vertices
    mIndexBufferMemOffset = vVertexBufMemReqs.size +
        (vIndexBufMemReqs.alignment - (vVertexBufMemReqs.size % vIndexBufMemReqs.alignment));

    mInnerVolumeBufferMemOffset = mIndexBufferMemOffset + vIndexBufMemReqs.size +
        (vInnerVolumeBufMemReqs.alignment - (vIndexBufMemReqs.size % vInnerVolumeBufMemReqs.alignment));

    mLeafVolumeBufferMemOffset = mInnerVolumeBufferMemOffset + vInnerVolumeBufMemReqs.size +
        (vLeafVolumeBufMemReqs.alignment - (vInnerVolumeBufMemReqs.size % vLeafVolumeBufMemReqs.alignment));

    mLightBufferMemOffset = mLeafVolumeBufferMemOffset + vLeafVolumeBufMemReqs.size +
        (vLightBufMemReqs.alignment - (vLeafVolumeBufMemReqs.size % vLightBufMemReqs.alignment));
    
    mMaterialBufferMemOffset = mLightBufferMemOffset + vLightBufMemReqs.size +
        (vMaterialBufMemReqs.alignment - (vLightBufMemReqs.size % vMaterialBufMemReqs.alignment));

    VkMemoryAllocateInfo vMemoryInfo = {};
    vMemoryInfo.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
    //vMemoryInfo.allocationSize = mIndexBufferMemOffset + vIndexBufMemReqs.size; <- original without volume data
    vMemoryInfo.allocationSize = mMaterialBufferMemOffset + vMaterialBufMemReqs.size;

    // find any supported and mappable memory type
    uint32_t vMemoryTypes = (vVertexBufMemReqs.memoryTypeBits & vIndexBufMemReqs.memoryTypeBits & vInnerVolumeBufMemReqs.memoryTypeBits & vLeafVolumeBufMemReqs.memoryTypeBits & vLightBufMemReqs.memoryTypeBits & vMaterialBufMemReqs.memoryTypeBits);
    for (uint32_t vIndex = 0; vIndex < aMemoryFlags.size(); vIndex++) {
        if ((vMemoryTypes & (1 << vIndex)) &&
            (aMemoryFlags[vIndex] & VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT) &&
            (aMemoryFlags[vIndex] & VK_MEMORY_PROPERTY_HOST_COHERENT_BIT)) {
            // TODO this may not be reachable <- Check it
            vMemoryInfo.memoryTypeIndex = vIndex;
            break;
        }
    }

    vResult = vkAllocateMemory(aDevice, &vMemoryInfo, nullptr, &mMemory);
    assert(vResult == VK_SUCCESS);

    vResult = vkBindBufferMemory(aDevice, mVertexBuffer, mMemory, 0);
    assert(vResult == VK_SUCCESS);

    vResult = vkBindBufferMemory(aDevice, mIndexBuffer, mMemory, mIndexBufferMemOffset);
    assert(vResult == VK_SUCCESS);

    vResult = vkBindBufferMemory(aDevice, mInnerVolumeBuffer, mMemory, mInnerVolumeBufferMemOffset);
    assert(vResult == VK_SUCCESS);

    vResult = vkBindBufferMemory(aDevice, mLeafVolumeBuffer, mMemory, mLeafVolumeBufferMemOffset);
    assert(vResult == VK_SUCCESS);

    vResult = vkBindBufferMemory(aDevice, mLightBuffer, mMemory, mLightBufferMemOffset);
    assert(vResult == VK_SUCCESS);

    vResult = vkBindBufferMemory(aDevice, mMaterialBuffer, mMemory, mMaterialBufferMemOffset);
    assert(vResult == VK_SUCCESS);


    uint8_t *vVertexBufferData, *vIndexBufferData, *vInnerVolumeBufferData, *vLeafVolumeBufferData, *vLightBufferData, *vMaterialBufferData;
    vResult = vkMapMemory(aDevice, mMemory, 0, VK_WHOLE_SIZE, 0, reinterpret_cast<void **>(&vVertexBufferData));
    assert(vResult == VK_SUCCESS);
     
    vIndexBufferData = vVertexBufferData + mIndexBufferMemOffset;
    vInnerVolumeBufferData = vVertexBufferData + mInnerVolumeBufferMemOffset;
    vLeafVolumeBufferData = vVertexBufferData + mLeafVolumeBufferMemOffset;
    vLightBufferData = vVertexBufferData + mLightBufferMemOffset;
    vMaterialBufferData = vVertexBufferData + mMaterialBufferMemOffset;

    VertexBufferWrite(vVertexBufferData); //later it will be more meshes
    IndexBufferWrite(vIndexBufferData);
    VolumeBufferWrite(vInnerVolumeBufferData, vLeafVolumeBufferData);
    LightBufferWrite(vLightBufferData);
    MaterialBufferWrite(vMaterialBufferData);

    vkUnmapMemory(aDevice, mMemory);//hope it will be good


    mPhotonTracer = std::make_shared<ArrakisPhotonTracerVulkan>(mLightManager, mMeshManager, mVolumeData, PHOTON_COUNT, false, aDevice, aRenderContext, &aMemoryFlags, 
                                                                mInnerVolumeBuffer, mLeafVolumeBuffer, mMaterialBuffer, GetVertexInputState(), GetInputAssemblyState()); //I don't like being here **mPhotonTracer cries**
    mPhotonTracer->SetVertexInfo(0, mVertexBuffer, mIndexBuffer, mIndexType);
}

void ArrakisRenderingPrimitiveVulkan::UpdateBuffers()
{
    std::cout<<"updating buffer"<<std::endl;
    VkResult U_ASSERT_ONLY vResult;
    uint8_t *vVertexBufferData, *vIndexBufferData, *vInnerVolumeBufferData, *vLeafVolumeBufferData, *vLightBufferData, *vMaterialBufferData;
    vResult = vkMapMemory(mDevice, mMemory, 0, VK_WHOLE_SIZE, 0, reinterpret_cast<void **>(&vVertexBufferData));
    assert(vResult == VK_SUCCESS);
     
    vIndexBufferData = vVertexBufferData + mIndexBufferMemOffset;
    vInnerVolumeBufferData = vVertexBufferData + mInnerVolumeBufferMemOffset;
    vLeafVolumeBufferData = vVertexBufferData + mLeafVolumeBufferMemOffset;
    vLightBufferData = vVertexBufferData + mLightBufferMemOffset;
    vMaterialBufferData = vVertexBufferData + mMaterialBufferMemOffset;

    VertexBufferWrite(vVertexBufferData); //later it will be more meshes
    IndexBufferWrite(vIndexBufferData);
    VolumeBufferWrite(vInnerVolumeBufferData, vLeafVolumeBufferData);
    LightBufferWrite(vLightBufferData);
    MaterialBufferWrite(vMaterialBufferData);

    vkUnmapMemory(mDevice, mMemory);//hope it will be good
}

void ArrakisRenderingPrimitiveVulkan::BindBuffers(VkCommandBuffer aCommandBuffer) const
{
    const VkDeviceSize vVertexbufferOffset = 0;
    vkCmdBindVertexBuffers(aCommandBuffer, 0, 1, &mVertexBuffer, &vVertexbufferOffset);
    vkCmdBindIndexBuffer(aCommandBuffer, mIndexBuffer, 0, mIndexType);
}

VkDeviceSize ArrakisRenderingPrimitiveVulkan::VertexBufferSize() const
{
    return mMeshManager.GetPrimitives().mPosition.size() * VertexStride();
}

VkDeviceSize ArrakisRenderingPrimitiveVulkan::IndexBufferSize() const
{
    return sizeof(uint32_t) * mMeshManager.GetPrimitives().mFace.size() * 3;
}

ArrakisRenderingPrimitiveVulkan::MESH ArrakisRenderingPrimitiveVulkan::GetMeshType() const
{
    return mMeshManager.GetPrimitives().mPrimitive;
}

uint32_t ArrakisRenderingPrimitiveVulkan::VertexStride()
{
    const int vCompCount = 10;
    return (sizeof(float) * vCompCount);// + sizeof(uint16_t);
}

std::vector<VkVertexInputAttributeDescription> ArrakisRenderingPrimitiveVulkan::VertexInputAttributes()
{
    std::vector<VkVertexInputAttributeDescription> vVertexInputAttributes(4);
    
    vVertexInputAttributes[0].location = 0;
    vVertexInputAttributes[0].binding = 0;
    vVertexInputAttributes[0].format = VK_FORMAT_R32G32B32_SFLOAT;
    vVertexInputAttributes[0].offset = 0;
    
    vVertexInputAttributes[1].location = 1;
    vVertexInputAttributes[1].binding = 0;
    vVertexInputAttributes[1].format = VK_FORMAT_R32G32B32_SFLOAT;
    vVertexInputAttributes[1].offset = sizeof(float) * 3;

    vVertexInputAttributes[2].location = 2;
    vVertexInputAttributes[2].binding = 0;
    vVertexInputAttributes[2].format = VK_FORMAT_R32G32B32_SFLOAT;
    vVertexInputAttributes[2].offset = sizeof(float) * 6;

    vVertexInputAttributes[3].location = 3;
    vVertexInputAttributes[3].binding = 0;
    vVertexInputAttributes[3].format = VK_FORMAT_R32_UINT;
    vVertexInputAttributes[3].offset = sizeof(float) * 9;

    return vVertexInputAttributes;
}

VkIndexType ArrakisRenderingPrimitiveVulkan::IndexType()
{   
    return VK_INDEX_TYPE_UINT32;  
}

void ArrakisRenderingPrimitiveVulkan::GetInnerVolumeBuffer(VkBuffer &buffer, VkDeviceSize &offset, VkDeviceSize &memsize)
{
    buffer = mInnerVolumeBuffer;
    offset = 0;
    memsize = VK_WHOLE_SIZE;
}

void ArrakisRenderingPrimitiveVulkan::GetLeafVolumeBuffer(VkBuffer &buffer, VkDeviceSize &offset, VkDeviceSize &memsize)
{
    buffer = mLeafVolumeBuffer;
    offset = 0;
    memsize = VK_WHOLE_SIZE;
}

void ArrakisRenderingPrimitiveVulkan::GetLightBuffer(VkBuffer &buffer, VkDeviceSize &offset, VkDeviceSize &memsize)
{
    buffer = mLightBuffer;
    offset = 0;
    memsize = VK_WHOLE_SIZE;
}

void ArrakisRenderingPrimitiveVulkan::GetPhotonmapBuffer(VkBuffer &buffer, VkDeviceSize &offset, VkDeviceSize &memsize)
{
    mPhotonTracer->GetPhotonmapBuffer(buffer, offset, memsize);
}

void ArrakisRenderingPrimitiveVulkan::GetMaterialBuffer(VkBuffer &buffer, VkDeviceSize &offset, VkDeviceSize &memsize)
{
    buffer = mMaterialBuffer;
    offset = 0;
    memsize = VK_WHOLE_SIZE;
}

void ArrakisRenderingPrimitiveVulkan::GetCacheBuffer(VkBuffer &buffer, VkDeviceSize &offset, VkDeviceSize &memsize)
{
    mPhotonTracer->GetCacheBuffer(buffer, offset, memsize);
}