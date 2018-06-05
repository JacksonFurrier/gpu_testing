#pragma once

#include <memory>
#include <vector>
#include <array>
#include <vulkan/vulkan.h>

#include "ArrakisRenderingPrimitive.h"
#include "ArrakisVolumeData.h"
#include "ArrakisLightManager.h"
#include "ArrakisMeshManager.h"
#include "ArrakisPhotonTracer.h"
#include "ArrakisPhotonTracerVulkan.h"
#include "ArrakisMaterialManager.h"
#include "ArrakisVolumeConfig.h"

class ArrakisRenderingPrimitiveVulkan{
public:
    using tPtr = std::shared_ptr<ArrakisRenderingPrimitiveVulkan>;
    using  tConstPtr = std::shared_ptr<const ArrakisRenderingPrimitiveVulkan>;

    using MESH = ArrakisRenderingPrimitive::PRIMITIVE;
    using Position = ArrakisRenderingPrimitive::Position;
    using Normal = ArrakisRenderingPrimitive::Normal;
    using Face = ArrakisRenderingPrimitive::Face;
    

    explicit ArrakisRenderingPrimitiveVulkan(MESH aPrimitive);
    void SetUpScene();

    const VkPipelineVertexInputStateCreateInfo& GetVertexInputState() const;
    const VkPipelineInputAssemblyStateCreateInfo& GetInputAssemblyState() const;
    void CommandbufferDraw(VkCommandBuffer aCommandBuffer, ArrakisRenderingPrimitive::PRIMITIVE aMesh);

    static VkVertexInputBindingDescription VertexInputBinding();
    static VkPipelineInputAssemblyStateCreateInfo& InputAssemblyState();

    void Build(const std::vector<std::array<float, 6>>& aVertices, const std::vector<std::array<int, 3>>& aFaces);
    void VertexBufferWrite(uint8_t* aVertexBufferData);
    void IndexBufferWrite(uint8_t* aIndexBufferData);
    void VolumeBufferWrite(uint8_t* aInnerIndexBufferData, uint8_t* aLeafIndexBufferData);
    void LightBufferWrite(uint8_t* aIndexBufferData);
    void MaterialBufferWrite(uint8_t* aIndexBufferData);

    //wont compile on mac!
    void AllocateResources(VkDevice aDevice, const std::vector<VkMemoryPropertyFlags>& aMemoryFlags, ArrakisRenderContextVulkan::tPtr aRenderContext);
    void BindBuffers(VkCommandBuffer aCommandBuffer) const;

    VkDeviceSize VertexBufferSize() const;
    VkDeviceSize IndexBufferSize() const;
    VkDeviceSize InnerVolumeBufferSize() const;
    VkDeviceSize LeafVolumeBufferSize() const;
    VkDeviceSize LightBufferSize() const;
    VkDeviceSize MaterialBufferSize() const;

    MESH GetMeshType() const;

    void GetInnerVolumeBuffer(VkBuffer &buffer, VkDeviceSize &offset, VkDeviceSize &memsize);
    void GetLeafVolumeBuffer(VkBuffer &buffer, VkDeviceSize &offset, VkDeviceSize &memsize);
    void GetLightBuffer(VkBuffer &buffer, VkDeviceSize &offset, VkDeviceSize &memsize);
    void GetPhotonmapBuffer(VkBuffer &buffer, VkDeviceSize &offset, VkDeviceSize &memsize);
    void GetMaterialBuffer(VkBuffer &buffer, VkDeviceSize &offset, VkDeviceSize &memsize);
    void GetCacheBuffer(VkBuffer &buffer, VkDeviceSize &offset, VkDeviceSize &memsize);
    

    void UpdateBuffers();

private:
    static uint32_t VertexStride();
            
    static std::vector<VkVertexInputAttributeDescription> VertexInputAttributes();
    static VkIndexType IndexType();

    ArrakisMeshManager mMeshManager;

    VkVertexInputBindingDescription mVertexInputBinding;

    VkPipelineVertexInputStateCreateInfo mVertexInputState;
    VkPipelineInputAssemblyStateCreateInfo mInputAssemblyState;

    std::vector<VkVertexInputAttributeDescription> mVertexInputAttrs;
    VkIndexType mIndexType;

    VkBuffer mVertexBuffer;
    VkBuffer mIndexBuffer;
    VkBuffer mInnerVolumeBuffer;
    VkBuffer mLeafVolumeBuffer;
    VkBuffer mLightBuffer;
    VkBuffer mMaterialBuffer;

    VkDeviceSize mVertexBufferSize;
    VkDeviceSize mIndexBufferSize;
    VkDeviceSize mInnerVolumeBufferSize;
    VkDeviceSize mLeafVolumeBufferSize;
    VkDeviceSize mLightBufferSize;
    VkDeviceSize mMaterialBufferSize;

    VkDeviceSize mIndexBufferMemOffset;
    VkDeviceSize mInnerVolumeBufferMemOffset;
    VkDeviceSize mLeafVolumeBufferMemOffset;
    VkDeviceSize mLightBufferMemOffset;
    VkDeviceSize mMaterialBufferMemOffset;
    VkDeviceMemory mMemory;

    std::vector<VkDrawIndexedIndirectCommand> mDrawCommands;

    ArrakisVolumeData mVolumeData;
    ArrakisLightManager mLightManager;
    ArrakisMaterialManager mMaterials;
    std::shared_ptr<ArrakisPhotonTracerVulkan> mPhotonTracer;



    std::vector<ArrakisPhotonTracer::TraceData> mPhotons;
    VkDevice mDevice;

    ArrakisVolueConfig mVolumeConfig;    
};