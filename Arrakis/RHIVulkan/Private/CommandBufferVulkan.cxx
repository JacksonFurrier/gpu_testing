#include "RHIVulkan/Public/CommandBufferVulkan.h"

#include <algorithm>
#include <cassert>
#include <vector>

#include "RHIVulkan/Public/BufferVulkan.h"
#include "RHIVulkan/Public/CommandQueueVulkan.h"
#include "RHIVulkan/Public/DescriptorSetVulkan.h"
#include "RHIVulkan/Public/DescriptorWriteVulkan.h"
#include "RHIVulkan/Public/PipelineLayoutVulkan.h"
#include "RHIVulkan/Public/PipelineVulkan.h"
#include "RHIVulkan/Public/RenderContextVulkan.h"
#include "RHIVulkan/Public/TextureVulkan.h"

void CommandBufferVulkan::StartRecording(BufferUsageType aType) {
    Clear();
    mQueue->ManualLock();
    //assert(mDescriptorWrite != nullptr);
    mRecording = true;
    UpdateBuffers();

    VkCommandBufferBeginInfo beginInfo = {};
    beginInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
    switch (aType) {
        case SINGLE_TIME:
            beginInfo.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;
            mCommandPool = mQueue->ManualGetTransitPool();
            break;
        case RENDER_PASS_CONTINUE:
            beginInfo.flags = VK_COMMAND_BUFFER_USAGE_RENDER_PASS_CONTINUE_BIT;
            mCommandPool = mQueue->ManualGetPool();
            break;
        case SIMULTANEOUS:
            beginInfo.flags = VK_COMMAND_BUFFER_USAGE_SIMULTANEOUS_USE_BIT;
            mCommandPool = mQueue->ManualGetPool();
            break;
    }

    VkCommandBufferAllocateInfo allocInfo = {};
    allocInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
    allocInfo.level =
      VK_COMMAND_BUFFER_LEVEL_PRIMARY;  //will need to support secondaries too -> only way to do multi threading ;)
    allocInfo.commandPool = mCommandPool;
    allocInfo.commandBufferCount = 1;
    vkAllocateCommandBuffers(mDevice->GetDevice(), &allocInfo, &mCommandBuffer);

    vkBeginCommandBuffer(mCommandBuffer, &beginInfo);
}

void CommandBufferVulkan::FinishRecording() {
    vkEndCommandBuffer(mCommandBuffer);
    mRecording = false;
    mQueue->ManualUnlock();
}

CommandBufferVulkan::CommandBufferVulkan(const DeviceVulkan* aDevice,
                                                       CommandQueueVulkan* aQueue)
  : mDevice(aDevice), mQueue(aQueue) {
}

CommandBufferVulkan::~CommandBufferVulkan() {
    Clear();
}

void CommandBufferVulkan::BindPipeline(Pipeline* aPipeline) {
#ifdef ASSERT_NOT_RECORDING_ENABLED
    assert(mRecording);
#endif
    auto vPipeline = static_cast<PipelineVulkan*>(aPipeline);
    if (vPipeline->GetType() == Pipeline::COMPUTEPIPELINE)
        vkCmdBindPipeline(mCommandBuffer, VK_PIPELINE_BIND_POINT_COMPUTE,
                          vPipeline->getPipeline());  //TODO: graphics pipeline
    else
        vkCmdBindPipeline(mCommandBuffer, VK_PIPELINE_BIND_POINT_GRAPHICS,
                          vPipeline->getPipeline());  //TODO: graphics pipeline
}

void CommandBufferVulkan::BindDescriptorSets(
  PipelineLayout* aPipelineLayout, const std::vector<DescriptorSet*>& aDescriptorSets,
  Pipeline::PipelineType aBindPoint, const DescriptorWrite* aWrite) {
    if (aDescriptorSets.size() == 0)
        return;  //Nothing to do
#ifdef ASSERT_NOT_RECORDING_ENABLED
    assert(mRecording);
#endif
    std::vector<VkDescriptorSet> vSets(aDescriptorSets.size());
    std::transform(aDescriptorSets.cbegin(), aDescriptorSets.cend(), vSets.begin(), [](auto aSet) {
        auto vSet = static_cast<DescriptorSetVulkan*>(aSet);
        return vSet->getSet();
    });
    auto vLayout = static_cast<PipelineLayoutVulkan*>(aPipelineLayout);

    auto vWrite = aWrite == nullptr ? mDescriptorWrite : aWrite;
    assert(vWrite != nullptr);

    std::vector<uint32_t> vOffsets =
      static_cast<const DescriptorWriteVulkan*>(vWrite)->getOffsets();

    //auto vBindPoint = aBindPoint == Pipeline::COMPUTEPIPELINE ? VK_PIPELINE_BIND_POINT_COMPUTE : VK_PIPELINE_BIND_POINT_COMPUTE
    VkPipelineBindPoint vBindPoint;

    switch (aBindPoint) {
        case Pipeline::COMPUTEPIPELINE:
            vBindPoint = VK_PIPELINE_BIND_POINT_COMPUTE;
            break;

        case Pipeline::GRAPHICSPIPELINE:
            vBindPoint = VK_PIPELINE_BIND_POINT_GRAPHICS;
            break;
    }
    vkCmdBindDescriptorSets(mCommandBuffer, vBindPoint, vLayout->getLayout(), 0, vSets.size(),
                            vSets.data(), vOffsets.size(), vOffsets.data());
}

void CommandBufferVulkan::CopyBuffers(const BufferVulkan* aSrcBuffer,
                                             BufferVulkan* aDstBuffer,
                                             const uint64_t aSrcOffset, const uint64_t aDstOffset,
                                             const uint64_t aSize) {
    VkBufferCopy vCopyRegion = {};
    vCopyRegion.srcOffset = aSrcOffset;
    vCopyRegion.dstOffset = aDstOffset;
    vCopyRegion.size = aSize;
    vkCmdCopyBuffer(mCommandBuffer, aSrcBuffer->mBuffer, aDstBuffer->mBuffer, 1, &vCopyRegion);
}

void CommandBufferVulkan::CopyBufferToTexture(
  const BufferVulkan* aSrcBuffer, TextureVulkan* aDstTexture,
  const uint32_t aSrcOffset, const uint32_t aBufferRowLength, const uint32_t aBufferImageHeight,
  const uint32_t aImageOffsetX, const uint32_t aImageOffsetY, const uint32_t aImageOffsetZ,
  const uint32_t aImageExtentX, const uint32_t aImageExtentY, const uint32_t aImageExtentZ,
  const uint64_t aSize) {
    VkBufferImageCopy vCopyRegion{};

    vCopyRegion.bufferOffset = aSrcOffset;
    vCopyRegion.bufferRowLength = aBufferRowLength;
    vCopyRegion.bufferImageHeight = aBufferImageHeight;

    vCopyRegion.imageOffset.x = aImageOffsetX;
    vCopyRegion.imageOffset.y = aImageOffsetY;
    vCopyRegion.imageOffset.z = aImageOffsetZ;

    vCopyRegion.imageExtent.width = aImageExtentX;
    vCopyRegion.imageExtent.height = aImageExtentY;
    vCopyRegion.imageExtent.depth = aImageExtentZ;

    vkCmdCopyBufferToImage(mCommandBuffer, aSrcBuffer->mBuffer, aDstTexture->mTexture,
                           aDstTexture->GetLayout(), 1, &vCopyRegion);
}

void CommandBufferVulkan::CopyBuffersVulkan(VkBuffer* aSrcBuffer, VkBuffer* aDstBuffer,
                                                   const uint64_t aSrcOffset,
                                                   const uint64_t aDstOffset,
                                                   const uint64_t aSize) {
    VkBufferCopy vCopyRegion = {};
    vCopyRegion.srcOffset = aSrcOffset;
    vCopyRegion.dstOffset = aDstOffset;
    vCopyRegion.size = aSize;

    if (aSrcBuffer != nullptr && aDstBuffer != nullptr)
        vkCmdCopyBuffer(mCommandBuffer, *aSrcBuffer, *aDstBuffer, 1, &vCopyRegion);
}

void CommandBufferVulkan::Dispatch(uint32_t aGroupCountX, uint32_t aGroupCountY,
                                          uint32_t aGroupCountZ) {
#ifdef ASSERT_NOT_RECORDING_ENABLED
    assert(mRecording);
#endif
    vkCmdDispatch(mCommandBuffer, aGroupCountX, aGroupCountY, aGroupCountZ);
}

void CommandBufferVulkan::Clear() {
    if (mCommandBuffer != VK_NULL_HANDLE) {
        assert(mCommandPool != VK_NULL_HANDLE);
        //TODO wait only for the command buffer
        //TODO do we need a mutex for the command buffer?
        vkDeviceWaitIdle(mDevice->GetDevice());
        mQueue->ManualLock();
        vkFreeCommandBuffers(mDevice->GetDevice(), mCommandPool, 1, &mCommandBuffer);
        mQueue->ManualUnlock();
    }
}
