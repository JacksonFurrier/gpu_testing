#include "ArrakisRenderingPrimitiveVulkan.h"
#include "ArrakisPyramid.h" //for educational use
#include <cassert>

#if defined(NDEBUG) && defined(__GNUC__)
#define U_ASSERT_ONLY __attribute__((unused))
#else
#define U_ASSERT_ONLY
#endif


ArrakisRenderingPrimitiveVulkan::ArrakisRenderingPrimitiveVulkan(MESH aPrimitive)
    : mPrimitive(aPrimitive),
      mVertexInputBinding(ArrakisRenderingPrimitiveVulkan::VertexInputBinding()),
      mVertexInputAttrs(ArrakisRenderingPrimitiveVulkan::VertexInputAttributes()),
      mVertexInputState(),
      mInputAssemblyState(ArrakisRenderingPrimitiveVulkan::InputAssemblyState()),
      mIndexType(ArrakisRenderingPrimitiveVulkan::IndexType())
{   
    mVertexInputState.sType = VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO;
    mVertexInputState.vertexBindingDescriptionCount = 1;
    mVertexInputState.pVertexBindingDescriptions = &mVertexInputBinding;
    mVertexInputState.vertexAttributeDescriptionCount = static_cast<uint32_t>(mVertexInputAttrs.size());
    mVertexInputState.pVertexAttributeDescriptions = mVertexInputAttrs.data();
    
    ArrakisPyramid<ArrakisRenderingPrimitiveVulkan> vArrakisPyramid(*this);//omg    
}

void ArrakisRenderingPrimitiveVulkan::LoadMeshFromFile()
{
    mModelLoader.LoadAsset("D:/Models/owl.stl");
    mModelLoader.GenerateMesh();
    mPrimitive = mModelLoader.GetPrimitve();//copy it for now
}

void ArrakisRenderingPrimitiveVulkan::LoadCornellBox()
{
    mModelLoader.LoadAsset("D:/Models/CornellBox-Original.obj");
    mModelLoader.GenerateMesh();
    mPrimitive = mModelLoader.GetPrimitve();//copy it for now
}

void ArrakisRenderingPrimitiveVulkan::GenerateBoundingBox(float aSize, bool aAdditive, const glm::vec3 &aColor)
{
    if (!aAdditive) {
        mPrimitive.mPosition.resize(0);
        mPrimitive.mNormal.resize(0);
        mPrimitive.mColor.resize(0);
        mPrimitive.mFace.resize(0);
    }
    int vIndex = mPrimitive.mPosition.size();
    mPrimitive.mPosition.resize(vIndex+8);
    mPrimitive.mNormal.resize(vIndex+8);
    mPrimitive.mColor.resize(vIndex+8);
    for (uint32_t i = 0; i < 8; ++i) {
        glm::vec3 vPos = 2.f * aSize * (glm::vec3(i % 2, (i/2) % 2, (i/4) % 2) - glm::vec3(0.5f));
        mPrimitive.mPosition[vIndex+i] = vPos;
        mPrimitive.mNormal[vIndex+i] = glm::normalize(-vPos);
        mPrimitive.mColor[vIndex+i] = aColor;
    }
    mPrimitive.mFace.push_back(ArrakisRenderingPrimitive::Face(vIndex+0,vIndex+1,vIndex+2)); //front
    mPrimitive.mFace.push_back(ArrakisRenderingPrimitive::Face(vIndex+3,vIndex+1,vIndex+2));

    mPrimitive.mFace.push_back(ArrakisRenderingPrimitive::Face(vIndex+4,vIndex+5,vIndex+6)); //back
    mPrimitive.mFace.push_back(ArrakisRenderingPrimitive::Face(vIndex+7,vIndex+5,vIndex+6));

    mPrimitive.mFace.push_back(ArrakisRenderingPrimitive::Face(vIndex+0,vIndex+1,vIndex+4)); //top
    mPrimitive.mFace.push_back(ArrakisRenderingPrimitive::Face(vIndex+5,vIndex+1,vIndex+4));

    mPrimitive.mFace.push_back(ArrakisRenderingPrimitive::Face(vIndex+2,vIndex+3,vIndex+6)); //bottom
    mPrimitive.mFace.push_back(ArrakisRenderingPrimitive::Face(vIndex+7,vIndex+3,vIndex+6));

    mPrimitive.mFace.push_back(ArrakisRenderingPrimitive::Face(vIndex+0,vIndex+2,vIndex+4)); //left
    mPrimitive.mFace.push_back(ArrakisRenderingPrimitive::Face(vIndex+6,vIndex+2,vIndex+4));

    mPrimitive.mFace.push_back(ArrakisRenderingPrimitive::Face(vIndex+1,vIndex+3,vIndex+5)); //right
    mPrimitive.mFace.push_back(ArrakisRenderingPrimitive::Face(vIndex+7,vIndex+3,vIndex+5));

    mVolumeData.LoadBunny(); //TODO: move this line to somewhere else
    //mVolumeData.LoadTest(glm::uvec3(32));
    mLightManager.LoadTestSceneLighting();
}

void ArrakisRenderingPrimitiveVulkan::FillScreenWithMesh()
{

    mPrimitive.mPosition.resize(3);
    mPrimitive.mNormal.resize(3);
    mPrimitive.mColor.resize(3);
    mPrimitive.mFace.resize(1);

    mPrimitive.mPosition[0].x = -2;
    mPrimitive.mPosition[0].y = -2;
    mPrimitive.mPosition[0].z = 2;

    mPrimitive.mPosition[1].x = 10;
    mPrimitive.mPosition[1].y = -2;
    mPrimitive.mPosition[1].z = 2;

    mPrimitive.mPosition[2].x = -2;
    mPrimitive.mPosition[2].y = 10;
    mPrimitive.mPosition[2].z = 2;

    mPrimitive.mColor[0].r = 1;
    mPrimitive.mColor[0].g = 0;
    mPrimitive.mColor[0].b = 0;

    mPrimitive.mColor[1].r = 0;
    mPrimitive.mColor[1].g = 1;
    mPrimitive.mColor[1].b = 0;

    mPrimitive.mColor[2].r = 0;
    mPrimitive.mColor[2].g = 0;
    mPrimitive.mColor[2].b = 1;

    for (int i = 0; i < 3; ++i) {

        mPrimitive.mNormal[i].x = mPrimitive.mNormal[i].y = 0;
        mPrimitive.mNormal[i].z = 1;

    }

    mPrimitive.mFace[0].v0 = 0;
    mPrimitive.mFace[0].v1 = 1;
    mPrimitive.mFace[0].v2 = 2;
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
    }

    if (aMesh == ArrakisRenderingPrimitive::PRIMITIVE::ARRAKIS)
    {
        const auto &vDraw = mDrawCommands[0]; //hard coded not correct right now
        vkCmdDrawIndexed(aCommandBuffer, vDraw.indexCount, vDraw.instanceCount, vDraw.firstIndex, vDraw.vertexOffset, vDraw.firstInstance);
    }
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
    mPrimitive.mPosition.reserve(aVertices.size());
    mPrimitive.mNormal.reserve(aVertices.size());
    for (const auto &vVertex : aVertices) {
        mPrimitive.mPosition.emplace_back(Position{ vVertex[0], vVertex[1], vVertex[2] });
        mPrimitive.mNormal.emplace_back(Normal{ vVertex[3], vVertex[4], vVertex[5] });
    }


    mPrimitive.mFace.reserve(aFaces.size());
    for (const auto &vFace : aFaces)
        mPrimitive.mFace.emplace_back(Face{ vFace[0], vFace[1], vFace[2] });
}

void ArrakisRenderingPrimitiveVulkan::VertexBufferWrite(uint8_t* aVertexBufferData)
{
    float *vDst = reinterpret_cast<float *>(aVertexBufferData);
    for (size_t i = 0; i < mPrimitive.mPosition.size(); i++) {
        const Position &vPosition = mPrimitive.mPosition[i];
        const Normal &vNormal = mPrimitive.mNormal[i];
        const ArrakisRenderingPrimitive::Color &vColor = mPrimitive.mColor[i];
        vDst[0] = vPosition.x;
        vDst[1] = vPosition.y;
        vDst[2] = vPosition.z;
        vDst[3] = vNormal.x;
        vDst[4] = vNormal.y;
        vDst[5] = vNormal.z;
        vDst[6] = vColor.r;
        vDst[7] = vColor.g;
        vDst[8] = vColor.b;
        vDst += 9;
    }
}

void ArrakisRenderingPrimitiveVulkan::IndexBufferWrite(uint8_t* aIndexBufferData)
{
    uint32_t *vDst = reinterpret_cast<uint32_t *>(aIndexBufferData);
    for (const auto &vFace : mPrimitive.mFace) {
        vDst[0] = vFace.v0;
        vDst[1] = vFace.v1;
        vDst[2] = vFace.v2;
        vDst += 3;
    }
}

void ArrakisRenderingPrimitiveVulkan::VolumeBufferWrite(uint8_t* aVolumeBufferData)
{
    mVolumeData.Write(aVolumeBufferData);
}

VkDeviceSize ArrakisRenderingPrimitiveVulkan::VolumeBufferSize() const
{
    VkDeviceSize vSize = mVolumeData.GetBufferSize();
    return vSize;
}

void ArrakisRenderingPrimitiveVulkan::LightBufferWrite(uint8_t* aIndexBufferData)
{
    mLightManager.Write(aIndexBufferData);
}

VkDeviceSize ArrakisRenderingPrimitiveVulkan::LightBufferSize() const
{
    VkDeviceSize vSize = mLightManager.GetBufferSize();
    return vSize;
}

void ArrakisRenderingPrimitiveVulkan::AllocateResources(VkDevice aDevice, const std::vector<VkMemoryPropertyFlags>& aMemoryFlags)
{
    uint32_t vFirstIndex = 0;
    int32_t vVertexOffset = 0;

    VkDrawIndexedIndirectCommand vDraw = {};
    vDraw.indexCount = mPrimitive.mFace.size() * 3;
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

    vBufferInfo.size = VolumeBufferSize();
    vBufferInfo.usage = VK_BUFFER_USAGE_STORAGE_BUFFER_BIT;
    vResult = vkCreateBuffer(aDevice, &vBufferInfo, nullptr, &mVolumeBuffer);
    assert(vResult == VK_SUCCESS);

    vBufferInfo.size = LightBufferSize();
    vBufferInfo.usage = VK_BUFFER_USAGE_STORAGE_BUFFER_BIT;
    vResult = vkCreateBuffer(aDevice, &vBufferInfo, nullptr, &mLightBuffer);
    assert(vResult == VK_SUCCESS);

    VkMemoryRequirements vVertexBufMemReqs, vIndexBufMemReqs, vVolumeBufMemReqs, vLightBufMemReqs;
    vkGetBufferMemoryRequirements(aDevice, mVertexBuffer, &vVertexBufMemReqs);
    vkGetBufferMemoryRequirements(aDevice, mIndexBuffer, &vIndexBufMemReqs);
    vkGetBufferMemoryRequirements(aDevice, mVolumeBuffer, &vVolumeBufMemReqs);
    vkGetBufferMemoryRequirements(aDevice, mLightBuffer, &vLightBufMemReqs);

    // indices follow vertices
    mIndexBufferMemOffset = vVertexBufMemReqs.size +
        (vIndexBufMemReqs.alignment - (vVertexBufMemReqs.size % vIndexBufMemReqs.alignment));

    mVolumeBufferMemOffset = mIndexBufferMemOffset + vIndexBufMemReqs.size +
        (vVolumeBufMemReqs.alignment - (vIndexBufMemReqs.size % vVolumeBufMemReqs.alignment));

    mLightBufferMemOffset = mVolumeBufferMemOffset + vVolumeBufMemReqs.size +
        (vLightBufMemReqs.alignment - (vVolumeBufMemReqs.size % vLightBufMemReqs.alignment));

    VkMemoryAllocateInfo vMemoryInfo = {};
    vMemoryInfo.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
    //vMemoryInfo.allocationSize = mIndexBufferMemOffset + vIndexBufMemReqs.size; <- original without volume data
    vMemoryInfo.allocationSize = mLightBufferMemOffset + vLightBufMemReqs.size;

    // find any supported and mappable memory type
    uint32_t vMemoryTypes = (vVertexBufMemReqs.memoryTypeBits & vIndexBufMemReqs.memoryTypeBits & vVolumeBufMemReqs.memoryTypeBits & vLightBufMemReqs.memoryTypeBits);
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

    vResult = vkBindBufferMemory(aDevice, mVolumeBuffer, mMemory, mVolumeBufferMemOffset);
    assert(vResult == VK_SUCCESS);

    vResult = vkBindBufferMemory(aDevice, mLightBuffer, mMemory, mLightBufferMemOffset);
    assert(vResult == VK_SUCCESS);


    uint8_t *vVertexBufferData, *vIndexBufferData, *vVolumeBufferData, *vLightBufferData;
    vResult = vkMapMemory(aDevice, mMemory, 0, VK_WHOLE_SIZE, 0, reinterpret_cast<void **>(&vVertexBufferData));
    assert(vResult == VK_SUCCESS);
     
    vIndexBufferData = vVertexBufferData + mIndexBufferMemOffset;
    vVolumeBufferData = vVertexBufferData + mVolumeBufferMemOffset;
    vLightBufferData = vVertexBufferData + mLightBufferMemOffset;

    VertexBufferWrite(vVertexBufferData); //later it will be more meshes
    IndexBufferWrite(vIndexBufferData);
    VolumeBufferWrite(vVolumeBufferData);
    LightBufferWrite(vLightBufferData);

    vkUnmapMemory(aDevice, mMemory);//hope it will be good
}

void ArrakisRenderingPrimitiveVulkan::BindBuffers(VkCommandBuffer aCommandBuffer) const
{
    const VkDeviceSize vVertexbufferOffset = 0;
    vkCmdBindVertexBuffers(aCommandBuffer, 0, 1, &mVertexBuffer, &vVertexbufferOffset);
    vkCmdBindIndexBuffer(aCommandBuffer, mIndexBuffer, 0, mIndexType);
}

VkDeviceSize ArrakisRenderingPrimitiveVulkan::VertexBufferSize() const
{
    return mPrimitive.mPosition.size() * VertexStride();
}

VkDeviceSize ArrakisRenderingPrimitiveVulkan::IndexBufferSize() const
{
    return sizeof(uint32_t) * mPrimitive.mFace.size() * 3;
}

ArrakisRenderingPrimitiveVulkan::MESH ArrakisRenderingPrimitiveVulkan::GetMeshType() const
{
    return mPrimitive.mPrimitive;
}

uint32_t ArrakisRenderingPrimitiveVulkan::VertexStride()
{
    const int vCompCount = 9;
    return (sizeof(float) * vCompCount);
}

std::vector<VkVertexInputAttributeDescription> ArrakisRenderingPrimitiveVulkan::VertexInputAttributes()
{
    std::vector<VkVertexInputAttributeDescription> vVertexInputAttributes(3);
    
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

    return vVertexInputAttributes;
}

VkIndexType ArrakisRenderingPrimitiveVulkan::IndexType()
{   
    return VK_INDEX_TYPE_UINT32;  
}

void ArrakisRenderingPrimitiveVulkan::GetVolumeBuffer(VkBuffer &buffer, VkDeviceSize &offset, VkDeviceSize &memsize)
{
    buffer = mVolumeBuffer;
    offset = 0;
    memsize = VK_WHOLE_SIZE;
}

void ArrakisRenderingPrimitiveVulkan::GetLightBuffer(VkBuffer &buffer, VkDeviceSize &offset, VkDeviceSize &memsize)
{
    buffer = mLightBuffer;
    offset = 0;
    memsize = VK_WHOLE_SIZE;
}