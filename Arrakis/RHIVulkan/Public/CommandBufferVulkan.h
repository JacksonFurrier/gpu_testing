#pragma once

#include "RHI/Public/CommandBuffer.h"

#include <mutex>

#include "RHIVulkan/Private/DeviceVulkan.h"  //TODO: Private?? WHY?

#define ASSERT_NOT_RECORDING_ENABLED

class CommandQueueVulkan;
class BufferVulkan;
class TextureVulkan;

class CommandBufferVulkan final : public CommandBuffer
{
  public:
    CommandBufferVulkan(const DeviceVulkan* aDevice,
                               CommandQueueVulkan* aQueue);
    ~CommandBufferVulkan() override;

    void StartRecording(BufferUsageType aType) override;
    void FinishRecording() override;

    void BindPipeline(Pipeline* aPipeline) override;
    void BindDescriptorSets(PipelineLayout* aPipelineLayout,
                            const std::vector<DescriptorSet*>& aDescriptorSets,
                            Pipeline::PipelineType aBindPoint,
                            const DescriptorWrite* aWrite = nullptr) override;
    void Dispatch(uint32_t aGroupCountX, uint32_t aGroupCountY, uint32_t aGroupCountZ) override;
    void CopyBuffers(const BufferVulkan* aSrcBuffer, BufferVulkan* aDstBuffer,
                     const uint64_t aSrcOffset, const uint64_t aDstOffset, const uint64_t aSize);

    void CopyBufferToTexture(const BufferVulkan* aSrcBuffer,
                             TextureVulkan* aDstTexture, const uint32_t aSrcOffset,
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
    const DeviceVulkan* mDevice;
    CommandQueueVulkan* mQueue;
    VkCommandPool mCommandPool = VK_NULL_HANDLE;
    VkCommandBuffer mCommandBuffer = VK_NULL_HANDLE;
    bool mRecording = false;
};