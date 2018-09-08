#pragma once

#include "RHI/Public/ArrakisGPUStreamer.h"

class ArrakisDeviceVulkan;
class ArrakisBufferVulkan;
class ArrakisCommandBufferVulkan;
class ArrakisQueueManagerVulkan;

class ArrakisGPUStreamerVulkan final : public ArrakisGPUStreamer
{
  public:
    ArrakisGPUStreamerVulkan(ArrakisDeviceVulkan* aDevice, ArrakisQueueManagerVulkan* aQueueMgr);
    ~ArrakisGPUStreamerVulkan();

    void UploadAsync(void* aSrcData, ArrakisBufferVulkan* aDstBuffer, uint64_t aSize,
                     uint32_t aAlignment, const std::condition_variable& aCV);
    void UploadBlocking();

  private:
    ArrakisDeviceVulkan* mDevice;
    ArrakisQueueManagerVulkan* mQueueManager;
    ArrakisCommandBufferVulkan* mCommandBuffer;
    std::array<ArrakisBufferVulkan*, 16> mStagingBuffers;
};