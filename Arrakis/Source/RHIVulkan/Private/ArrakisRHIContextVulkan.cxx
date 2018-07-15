#include "ArrakisRHIContextVulkan.h"
#include <assert.h>

#if defined(NDEBUG) && defined(__GNUC__)
    #define U_ASSERT_ONLY __attribute__((unused))
#else
    #define U_ASSERT_ONLY
#endif

ArrakisRHIContextVulkan::ArrakisRHIContextVulkan()
{
    CreateCommandPool();
}

ArrakisRHIContextVulkan::~ArrakisRHIContextVulkan()
{

}

void ArrakisRHIContextVulkan::CreateCommandPool()
{    
    VkResult U_ASSERT_ONLY vResult;

    const uint8_t vGraphics = QueueIndex::Graphics;
    const uint8_t vCompute = QueueIndex::Compute;
    const uint8_t vTransfer = QueueIndex::Transfer;

    const auto* vDevice = mRHI->mDevice;

    VkCommandPoolCreateInfo vPoolInfo = {};
    vPoolInfo.sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO;
    vPoolInfo.queueFamilyIndex = vDevice->mQueueFamily[vCompute];

    vResult = vkCreateCommandPool(vDevice->GetDevice(), &vPoolInfo, nullptr, &mComputePool);
    assert(vResult == VK_SUCCESS);

    vPoolInfo = {};
    vPoolInfo.sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO;
    vPoolInfo.queueFamilyIndex = vDevice->mQueueFamily[vGraphics];

    vResult = vkCreateCommandPool(vDevice->GetDevice(), &vPoolInfo, nullptr, &mGraphicsPool);
    assert(vResult == VK_SUCCESS);
}

void ArrakisRHIContextVulkan::AcquireBackBuffer()
{    
    VkResult U_ASSERT_ONLY vResult;
    
    if(false && mAcquiredBackbuffer.mAcquireSemaphore != VK_NULL_HANDLE)    
        return;
            
    auto &vBuffer = mBackbuffers.front();

    vResult = vkWaitForFences(mDevice->GetDevice(), 1, &vBuffer.mPresentFence, true, UINT64_MAX);
    assert(vResult == VK_SUCCESS);

    vResult = vkResetFences(mDevice->GetDevice(), 1, &vBuffer.mPresentFence);
    assert(vResult == VK_SUCCESS);

    vResult = vkAcquireNextImageKHR(mDevice->GetDevice(), mSwapchain, UINT64_MAX, vBuffer.mAcquireSemaphore, VK_NULL_HANDLE, &vBuffer.mImageIndex);
    assert(vResult == VK_SUCCESS);

    mAcquiredBackbuffer = vBuffer;
    mBackbuffers.pop();
    
}