#include "RHIVulkan/Public/ArrakisGPUStreamerVulkan.h"
#include "RHIVulkan/Private/ArrakisDeviceVulkan.h"
#include "RHIVulkan/Public/ArrakisBufferVulkan.h"
#include "RHIVulkan/Public/ArrakisCommandBufferVulkan.h"
#include "RHIVulkan/Public/ArrakisCommandQueueVulkan.h"
#include "RHIVulkan/Public/ArrakisQueueManagerVulkan.h"

ArrakisGPUStreamerVulkan::ArrakisGPUStreamerVulkan(ArrakisDeviceVulkan* aDevice,
                                                   ArrakisQueueManagerVulkan* aQueueMgr)
  : mDevice(aDevice), mQueueManager(aQueueMgr) {
}

ArrakisGPUStreamerVulkan::~ArrakisGPUStreamerVulkan() {
    for (const auto vBuffer : mStagingBuffers) {
        delete vBuffer;
    }
}

void ArrakisGPUStreamerVulkan::UploadAsync(void* aSrcData, ArrakisBufferVulkan* aDstBuffer,
                                           uint64_t aSize, uint32_t aAlignment,
                                           const std::condition_variable& aCV) {
    //Check preallocated staging buffers if there is any
    auto vBufferIt = std::find_if(
      mStagingBuffers.begin(), mStagingBuffers.end(), [aSize](const ArrakisBufferVulkan* aBuffer) {
          if (aBuffer == nullptr) {
              return false;
          }
          else if (aBuffer->GetSize() >= aSize) {  //more checking needed for memory usage
              return true;
          }
      });

    //if there is no such buffer -> create one
    auto vSrcBuffer =
      new ArrakisBufferVulkan(mDevice, ArrakisBufferType::TRANSFER_SRC, 0, nullptr, aSize);
    if (vBufferIt != mStagingBuffers.end()) {
        vSrcBuffer = *vBufferIt;
    }

    //when created -> copy host pointer to it
    vSrcBuffer->Create(std::move(aSize));
    vSrcBuffer->UploadData(aSrcData, aSize);
    //after getting copied

    const auto vProperties = ArrakisQueueManager::QueuePropertyFlag::TRANSFER_BIT;
    auto vCommandQueue = mQueueManager->GetCommandQueue(vProperties, false);

    mCommandBuffer = new ArrakisCommandBufferVulkan(
      mDevice, dynamic_cast<ArrakisCommandQueueVulkan*>(vCommandQueue));

    const auto vUsage = ArrakisCommandBuffer::BufferUsageType::SINGLE_TIME;
    mCommandBuffer->StartRecording(vUsage);

    uint64_t aSrcOffset = 0;
    uint64_t aDstOffset = 0;

    mCommandBuffer->CopyBuffers(vSrcBuffer, aDstBuffer, aSrcOffset, aDstOffset, aSize);

    mCommandBuffer->FinishRecording();
}

void ArrakisGPUStreamerVulkan::UploadAsync(
  void* aSrcData, ArrakisTextureVulkan* aDstTexture, const uint32_t aSrcOffset,
  const uint32_t aBufferRowLength, const uint32_t aBufferImageHeight, const uint32_t aImageOffsetX,
  const uint32_t aImageOffsetY, const uint32_t aImageOffsetZ, const uint32_t aImageExtentX,
  const uint32_t aImageExtentY, const uint32_t aImageExtentZ, const uint64_t aSize,
  const std::condition_variable& aCV) {
    //Check preallocated staging buffers if there is any
    auto vBufferIt = std::find_if(
      mStagingBuffers.begin(), mStagingBuffers.end(), [aSize](const ArrakisBufferVulkan* aBuffer) {
          if (aBuffer == nullptr) {
              return false;
          }
          else if (aBuffer->GetSize() >= aSize) {  //more checking needed for memory usage
              return true;
          }
      });

    //if there is no such buffer -> create one
    auto vSrcBuffer =
      new ArrakisBufferVulkan(mDevice, ArrakisBufferType::TRANSFER_SRC, 0, nullptr, aSize);
    if (vBufferIt != mStagingBuffers.end()) {
        vSrcBuffer = *vBufferIt;
    }

    //when created -> copy host pointer to it
    vSrcBuffer->Create(std::move(aSize));
    vSrcBuffer->UploadData(aSrcData, aSize);
    //after getting copied

    const auto vProperties = ArrakisQueueManager::QueuePropertyFlag::TRANSFER_BIT;
    auto vCommandQueue = mQueueManager->GetCommandQueue(vProperties, false);

    mCommandBuffer = new ArrakisCommandBufferVulkan(
      mDevice, dynamic_cast<ArrakisCommandQueueVulkan*>(vCommandQueue));

    const auto vUsage = ArrakisCommandBuffer::BufferUsageType::SINGLE_TIME;
    mCommandBuffer->StartRecording(vUsage);

    uint64_t aSrcOffset = 0;
    uint64_t aDstOffset = 0;

    mCommandBuffer->CopyBufferToTexture(
      vSrcBuffer, aDstTexture, aSrcOffset, aBufferRowLength, aBufferImageHeight, aImageOffsetX,
      aImageOffsetY, aImageOffsetZ, aImageExtentX, aImageExtentY, aImageExtentZ, aSize);

    mCommandBuffer->FinishRecording();
}