#pragma once

#include "RHI/Public/ArrakisCommandBuffer.h"

#include <mutex>

#include "RHIVulkan/Private/ArrakisDeviceVulkan.h"  //TODO: Private?? WHY?

#define ASSERT_NOT_RECORDING_ENABLED

class ArrakisCommandQueueVulkan;
class ArrakisBufferVulkan;
class ArrakisTextureVulkan;

class ArrakisCommandBufferVulkan final : public ArrakisCommandBuffer
{
  public:
    ArrakisCommandBufferVulkan(const ArrakisDeviceVulkan* aDevice,
                               ArrakisCommandQueueVulkan* aQueue);
    ~ArrakisCommandBufferVulkan() override;

    void StartRecording(BufferUsageType aType) override;
    void FinishRecording() override;

    void BindPipeline(ArrakisPipeline* aPipeline) override;
    void BindDescriptorSets(ArrakisPipelineLayout* aPipelineLayout,
                            const std::vector<ArrakisDescriptorSet*>& aDescriptorSets,
                            ArrakisPipeline::PipelineType aBindPoint,
                            const ArrakisDescriptorWrite* aWrite = nullptr) override;
    void Dispatch(uint32_t aGroupCountX, uint32_t aGroupCountY, uint32_t aGroupCountZ) override;
    void CopyBuffers(const ArrakisBufferVulkan* aSrcBuffer, ArrakisBufferVulkan* aDstBuffer,
                     const uint64_t aSrcOffset, const uint64_t aDstOffset, const uint64_t aSize);

    void CopyBufferToTexture(const ArrakisBufferVulkan* aSrcBuffer,
                             ArrakisTextureVulkan* aDstTexture, const uint32_t aSrcOffset,
                             const uint32_t aBufferRowLength, const uint32_t aBufferImageHeight,
                             const uint32_t aImageOffsetX, const uint32_t aImageOffsetY,
                             const uint32_t aImageOffsetZ, const uint32_t aImageExtentX,
                             const uint32_t aImageExtentY, const uint32_t aImageExtentZ,
                             const uint64_t aSize);

    void CopyBuffersVulkan(VkBuffer* aSrcBuffer, VkBuffer* aDstBuffer, const uint64_t aSrcOffset,
                           const uint64_t aDstOffset, const uint64_t aSize);

    void Clear() override;

    VkCommandBuffer& getBuffer() { return mCommandBuffer; }
    const VkCommandBuffer& getBuffer() const { return mCommandBuffer; }

    VkCommandBuffer GetCommandBuffer() const { return mCommandBuffer; }

  private:
    const ArrakisDeviceVulkan* mDevice;
    ArrakisCommandQueueVulkan* mQueue;
    VkCommandPool mCommandPool = VK_NULL_HANDLE;
    VkCommandBuffer mCommandBuffer = VK_NULL_HANDLE;
    bool mRecording = false;
};