#pragma once

#include "RHI/Public/ArrakisGPUStreamer.h"

class ArrakisDeviceVulkan;
class ArrakisBufferVulkan;
class ArrakisCommandBufferVulkan;
class ArrakisQueueManagerVulkan;
class ArrakisTextureVulkan;

class ArrakisGPUStreamerVulkan final : public ArrakisGPUStreamer
{
  public:
    ArrakisGPUStreamerVulkan(ArrakisDeviceVulkan* aDevice, ArrakisQueueManagerVulkan* aQueueMgr);
    ~ArrakisGPUStreamerVulkan();

    void UploadAsync(void* aSrcData, ArrakisBufferVulkan* aDstBuffer, uint64_t aSize,
                     uint32_t aAlignment, const std::condition_variable& aCV);

    void UploadAsync(void* aSrcData, ArrakisTextureVulkan* aDstTexture, const uint32_t aSrcOffset,
                     const uint32_t aBufferRowLength, const uint32_t aBufferImageHeight,
                     const uint32_t aImageOffsetX, const uint32_t aImageOffsetY,
                     const uint32_t aImageOffsetZ, const uint32_t aImageExtentX,
                     const uint32_t aImageExtentY, const uint32_t aImageExtentZ,
                     const uint64_t aSize, const std::condition_variable& aCV);

    void UploadBlocking();

  private:
    ArrakisDeviceVulkan* mDevice;
    ArrakisQueueManagerVulkan* mQueueManager;
    ArrakisCommandBufferVulkan* mCommandBuffer;
    std::array<ArrakisBufferVulkan*, 16> mStagingBuffers;
};