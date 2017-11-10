#pragma once

#include <memory>
#include <vector>
#include <array>
#include <vulkan/vulkan.h>

#include "ArrakisRenderingPrimitive.h"
#include "ArrakisModelLoader.h"

class ArrakisRenderingPrimitiveVulkan{
public:
    using tPtr = std::shared_ptr<ArrakisRenderingPrimitiveVulkan>;
    using  tConstPtr = std::shared_ptr<const ArrakisRenderingPrimitiveVulkan>;

    using MESH = ArrakisRenderingPrimitive::PRIMITIVE;
    using Position = ArrakisRenderingPrimitive::Position;
    using Normal = ArrakisRenderingPrimitive::Normal;
    using Face = ArrakisRenderingPrimitive::Face;
    

    explicit ArrakisRenderingPrimitiveVulkan(MESH aPrimitive);
    void LoadMeshFromFile();
    void FillScreenWithMesh();

    const VkPipelineVertexInputStateCreateInfo& GetVertexInputState() const;
    const VkPipelineInputAssemblyStateCreateInfo& GetInputAssemblyState() const;
    void CommandbufferDraw(VkCommandBuffer aCommandBuffer, ArrakisRenderingPrimitive::PRIMITIVE aMesh);

    static VkVertexInputBindingDescription VertexInputBinding();
    static VkPipelineInputAssemblyStateCreateInfo& InputAssemblyState();

    void Build(const std::vector<std::array<float, 6>>& aVertices, const std::vector<std::array<int, 3>>& aFaces);
    void VertexBufferWrite(uint8_t* aVertexBufferData);
    void IndexBufferWrite(uint8_t* aIndexBufferData);

    //wont compile on mac!
    void AllocateResources(VkDevice aDevice, const std::vector<VkMemoryPropertyFlags>& aMemoryFlags);
    void BindBuffers(VkCommandBuffer aCommandBuffer) const;

    VkDeviceSize VertexBufferSize() const;
    VkDeviceSize IndexBufferSize() const;

    MESH GetMeshType() const;

private:
    static uint32_t VertexStride();
            
    static std::vector<VkVertexInputAttributeDescription> VertexInputAttributes();
    static VkIndexType IndexType();

    ArrakisRenderingPrimitive mPrimitive;

    VkVertexInputBindingDescription mVertexInputBinding;

    VkPipelineVertexInputStateCreateInfo mVertexInputState;
    VkPipelineInputAssemblyStateCreateInfo mInputAssemblyState;

    std::vector<VkVertexInputAttributeDescription> mVertexInputAttrs;
    VkIndexType mIndexType;

    VkBuffer mVertexBuffer;
    VkBuffer mIndexBuffer;

    VkDeviceSize mVertexBufferSize;
    VkDeviceSize mIndexBufferSize;

    VkDeviceSize mIndexBufferMemOffset;
    VkDeviceMemory mMemory;

    std::vector<VkDrawIndexedIndirectCommand> mDrawCommands;
    ArrakisModelLoader mModelLoader;
};