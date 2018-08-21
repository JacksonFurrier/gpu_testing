#include "ArrakisRenderContextVulkan.h"

#include <assert.h>

#include "ArrakisCommandQueueVulkan.h"
#include "ArrakisQueueManagerVulkan.h"

#if defined(NDEBUG) && defined(__GNUC__)
#    define U_ASSERT_ONLY __attribute__((unused))
#else
#    define U_ASSERT_ONLY
#endif

ArrakisRenderContextVulkan::ArrakisRenderContextVulkan(ArrakisDynamicRHIVulkan* aRHI)
  : mRHI(aRHI),
    mDevice(aRHI->mDevice),
    mBackbufferCount(2)  //default
{
    //CreateCommandPool();
    //graphics queue, not thread safe
    mPresentQueue = static_cast<ArrakisCommandQueueVulkan*>(
      mDevice->GetQueueManager()->GetCommandQueue(ArrakisQueueManager::GRAPHICS_BIT, false));
    //compute and transfer queue, thread safe
    mGlobalComputeQueue =
      static_cast<ArrakisCommandQueueVulkan*>(mDevice->GetQueueManager()->GetCommandQueue(
        ArrakisQueueManager::COMPUTE_BIT | ArrakisQueueManager::TRANSFER_BIT, true));
    CreateBackbuffers();
}

ArrakisRenderContextVulkan::~ArrakisRenderContextVulkan() {
}

ArrakisCommandQueueVulkan* ArrakisRenderContextVulkan::GetGlobalComputeQueue() const {
    return mGlobalComputeQueue;
}

// void ArrakisRenderContextVulkan::CreateCommandPool() {
//     VkResult U_ASSERT_ONLY vResult;

//     const uint8_t vGraphics = QueueIndex::Graphics;
//     const uint8_t vCompute = QueueIndex::Compute;
//     const uint8_t vTransfer = QueueIndex::Transfer;

//     const auto* vDevice = mRHI->mDevice;

//     /*VkCommandPoolCreateInfo vPoolInfo = {};
//     vPoolInfo.sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO;
//     vPoolInfo.queueFamilyIndex = vDevice->mQueueFamily[vCompute];

//     vResult = vkCreateCommandPool(vDevice->GetDevice(), &vPoolInfo, nullptr, &mComputePool);
//     assert(vResult == VK_SUCCESS);

//     vPoolInfo = {};
//     vPoolInfo.sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO;
//     vPoolInfo.queueFamilyIndex = vDevice->mQueueFamily[vGraphics];

//     vResult = vkCreateCommandPool(vDevice->GetDevice(), &vPoolInfo, nullptr, &mGraphicsPool);
//     assert(vResult == VK_SUCCESS);*/

//     //TODO
// }

void ArrakisRenderContextVulkan::CreateBackbuffers() {
    VkResult U_ASSERT_ONLY vResult;
    VkSemaphoreCreateInfo vSemaphoreInfo = {};
    vSemaphoreInfo.sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO;

    VkFenceCreateInfo vFenceInfo = {};
    vFenceInfo.sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO;
    vFenceInfo.flags = VK_FENCE_CREATE_SIGNALED_BIT;

    const uint32_t vCount = mBackbufferCount;
    for (uint32_t i = 0; i < vCount; i++) {
        ArrakisBackbuffer vBuffer = {};
        vResult = vkCreateSemaphore(mDevice->GetDevice(), &vSemaphoreInfo, nullptr,
                                    &vBuffer.mAcquireSemaphore);
        assert(vResult == VK_SUCCESS);

        vResult = vkCreateSemaphore(mDevice->GetDevice(), &vSemaphoreInfo, nullptr,
                                    &vBuffer.mRenderSemaphore);
        assert(vResult == VK_SUCCESS);

        vResult = vkCreateSemaphore(mDevice->GetDevice(), &vSemaphoreInfo, nullptr,
                                    &vBuffer.mGuiRenderSemaphore);
        assert(vResult == VK_SUCCESS);

        vResult = vkCreateFence(mDevice->GetDevice(), &vFenceInfo, nullptr, &vBuffer.mPresentFence);
        assert(vResult == VK_SUCCESS);

        mBackbuffers.push(vBuffer);
    }
}

void ArrakisRenderContextVulkan::AcquireBackBuffer() {
    VkResult U_ASSERT_ONLY vResult;

    if (false && mAcquiredBackbuffer.mAcquireSemaphore != VK_NULL_HANDLE)
        return;

    auto& vBuffer = mBackbuffers.front();

    vResult = vkWaitForFences(mDevice->GetDevice(), 1, &vBuffer.mPresentFence, true, UINT64_MAX);
    assert(vResult == VK_SUCCESS);

    vResult = vkResetFences(mDevice->GetDevice(), 1, &vBuffer.mPresentFence);
    assert(vResult == VK_SUCCESS);

    vResult =
      vkAcquireNextImageKHR(mDevice->GetDevice(), mSwapchain, UINT64_MAX, vBuffer.mAcquireSemaphore,
                            VK_NULL_HANDLE, &vBuffer.mImageIndex);
    assert(vResult == VK_SUCCESS);

    mAcquiredBackbuffer = vBuffer;
    mBackbuffers.pop();
}

void ArrakisRenderContextVulkan::Present() {
    // UpdateCamera(); just a placeholder for now on
    VkResult U_ASSERT_ONLY vResult;

    const auto& vBuffer = mAcquiredBackbuffer;

    VkPresentInfoKHR vPresentInfo = {};
    vPresentInfo.sType = VK_STRUCTURE_TYPE_PRESENT_INFO_KHR;
    vPresentInfo.waitSemaphoreCount = 1;
    vPresentInfo.pWaitSemaphores = &vBuffer.mGuiRenderSemaphore;
    vPresentInfo.swapchainCount = 1;
    vPresentInfo.pSwapchains = &mSwapchain;
    vPresentInfo.pImageIndices = &vBuffer.mImageIndex;

    //Lock is not neccessary if it is ensured that the queue is not concurrent
    mPresentQueue->ManualLock();
    //This can be done in advance to avoid pointer usage
    auto vQueue = mPresentQueue->ManualGetQueue();

    vResult = vkQueuePresentKHR(vQueue, &vPresentInfo);
    assert(vResult == VK_SUCCESS);

    vResult = vkQueueSubmit(vQueue, 0, nullptr, vBuffer.mPresentFence);
    assert(vResult == VK_SUCCESS);

    mPresentQueue->ManualUnlock();

    mBackbuffers.push(vBuffer);
}

void ArrakisRenderContextVulkan::RHIWaitComputeFence() {
}

void ArrakisRenderContextVulkan::RHISetComputeShader() {
}

void ArrakisRenderContextVulkan::RHIDispatchComputeShader(uint32_t aGroupSizeX,
                                                          uint32_t aGroupSizeY,
                                                          uint32_t aGroupSizeZ) const {
    /*VkCommandBufferAllocateInfo allocInfo = {};
    allocInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
    allocInfo.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
    allocInfo.commandPool = mComputePool;
    allocInfo.commandBufferCount = 1;
    VkCommandBuffer vCommandBuffer;
    vkAllocateCommandBuffers(mRHI->mDevice->GetDevice(), &allocInfo, &vCommandBuffer);
    VkCommandBufferBeginInfo beginInfo = {};
    beginInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
    beginInfo.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;
    vkBeginCommandBuffer(vCommandBuffer, &beginInfo);

    vkCmdBindPipeline(vCommandBuffer, VK_PIPELINE_BIND_POINT_COMPUTE, pipeline);

    std::vector<VkDescriptorSet> sets = {descriptorSet};
    vkCmdBindDescriptorSets(vCommandBuffer, VK_PIPELINE_BIND_POINT_COMPUTE, pipelineLayout, 0,
                            sets.size(), sets.data(), 0, nullptr);

    vkCmdDispatch(vCommandBuffer, aGroupSizeX, aGroupSizeY, aGroupSizeZ);

    vkEndCommandBuffer(vCommandBuffer);
    VkSubmitInfo submitInfo = {};
    submitInfo.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
    submitInfo.commandBufferCount = 1;
    submitInfo.pCommandBuffers = &vCommandBuffer;
    vkQueueSubmit(queue, 1, &submitInfo, VK_NULL_HANDLE);
    vkQueueWaitIdle(queue);
    vkFreeCommandBuffers(mRHI->mDevice->GetDevice(), mComputePool, 1, &vCommandBuffer);*/
}

void ArrakisRenderContextVulkan::RHIDispatchIndirectComputeShader() {
}

void ArrakisRenderContextVulkan::RHISetShaderTexture() {
}

void ArrakisRenderContextVulkan::RHISetShaderSampler() {
}

void ArrakisRenderContextVulkan::RHISetShaderBuffer() {
}

void ArrakisRenderContextVulkan::RHISetShaderParameter() {
}

void ArrakisRenderContextVulkan::RHIPushEvent() {
}

void ArrakisRenderContextVulkan::RHIPopEvent() {
}

void ArrakisRenderContextVulkan::RHISubmitCommandsHint() {
}  //submission of command buffer to the GPU

void ArrakisRenderContextVulkan::RHISetMultipleViewports() {
}  //TODO:  VR/AR

void ArrakisRenderContextVulkan::RHICopyToResolveTarget() {
}  // Explicitly resolves from readable -> writable

void ArrakisRenderContextVulkan::RHITransitionResources() {
}  // Explicit transition from Gfx -> Gfx and Gfx -> Compute

// For rendering and some interactions with compute
void ArrakisRenderContextVulkan::RHIBeginFrame() {
}

void ArrakisRenderContextVulkan::RHIEndFrame() {
}

void ArrakisRenderContextVulkan::RHIBeginScene() {
}

void ArrakisRenderContextVulkan::RHIEndScene() {
}

void ArrakisRenderContextVulkan::RHISetStreamSource() {
}

void ArrakisRenderContextVulkan::RHISetRasterizerState() {
}

void ArrakisRenderContextVulkan::RHISetViewPort() {
}
void ArrakisRenderContextVulkan::RHISetStereoViewport() {
}  //TODO: VR/AR

void ArrakisRenderContextVulkan::SetScissorRect() {
}

void ArrakisRenderContextVulkan::RHISetDepthStencilState() {
}

void ArrakisRenderContextVulkan::RHISetBlendState() {
}
void ArrakisRenderContextVulkan::RHISetBlendFactor() {
}

//additional settings
void ArrakisRenderContextVulkan::RHISetShaderResourceViewParameter() {
}

//setting render targets
void ArrakisRenderContextVulkan::RHISetRenderTargets() {
}

void ArrakisRenderContextVulkan::RHISetRenderTarget() {
}  //Do we really need this?

void ArrakisRenderContextVulkan::RHISetRenderTargetsAndClear() {
}

void ArrakisRenderContextVulkan::RHISetRenderTargetAndClear() {
}

//target setting functions
void ArrakisRenderContextVulkan::RHIBindClearMRTValues() {
}

//drawing commands
void ArrakisRenderContextVulkan::RHIDrawPrimitive() {
}

void ArrakisRenderContextVulkan::RHIDrawPrimitiveIndirect() {
}

void ArrakisRenderContextVulkan::RHIDrawIndexedIndirect() {
}

void ArrakisRenderContextVulkan::RHIDrawIndexedPrimitive() {
}

void ArrakisRenderContextVulkan::RHIDrawIndexedPrimitiveIndirect() {
}