#pragma once

#include "RHI/Public/GPUStreamer.h"

class DeviceVulkan;
class BufferVulkan;
class CommandBufferVulkan;
class QueueManagerVulkan;
class TextureVulkan;

class GPUStreamerVulkan final : public GPUStreamer
{
  public:
    GPUStreamerVulkan(DeviceVulkan* aDevice, QueueManagerVulkan* aQueueMgr);
    ~GPUStreamerVulkan();

    void UploadAsync(void* aSrcData, BufferVulkan* aDstBuffer, uint64_t aSize,
                     uint32_t aAlignment, const std::condition_variable& aCV);

    void UploadAsync(void* aSrcData, TextureVulkan* aDstTexture, const uint32_t aSrcOffset,
                     const uint32_t aBufferRowLength, const uint32_t aBufferImageHeight,
                     const uint32_t aImageOffsetX, const uint32_t aImageOffsetY,
                     const uint32_t aImageOffsetZ, const uint32_t aImageExtentX,
                     const uint32_t aImageExtentY, const uint32_t aImageExtentZ,
                     const uint64_t aSize, const std::condition_variable& aCV);

    void UploadBlocking();

  private:
    DeviceVulkan* mDevice;
    QueueManagerVulkan* mQueueManager;
    CommandBufferVulkan* mCommandBuffer;
    std::array<BufferVulkan*, 16> mStagingBuffers;
};