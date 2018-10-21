#include "RHIVulkan/Public/ArrakisCommandQueueVulkan.h"

#include <cassert>

#include "RHIVulkan/Public/ArrakisCommandBufferVulkan.h"

//TODO add an option to wait for buffer to finish
void ArrakisCommandQueueVulkan::Execute(ArrakisCommandBuffer* aBuffer) {
    LockGuard vLock(mConcurrent, mMutex);
    auto vBuffer = static_cast<ArrakisCommandBufferVulkan*>(aBuffer);
    VkSubmitInfo submitInfo = {};
    submitInfo.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
    submitInfo.commandBufferCount = 1;
    submitInfo.pCommandBuffers = &vBuffer->getBuffer();
    vkQueueSubmit(mQueue, 1, &submitInfo, VK_NULL_HANDLE);
}

void ArrakisCommandQueueVulkan::WaitForIdle() {
    LockGuard vLock(mConcurrent, mMutex);  //Do we need to lock here
    vkQueueWaitIdle(mQueue);
}

ArrakisCommandQueueVulkan::ArrakisCommandQueueVulkan(VkDevice aDevice, VkQueue aQueue,
                                                     uint32_t aQueueFamily)
  : ArrakisCommandQueue(aQueueFamily), mDevice(aDevice), mQueue(aQueue) {
    VkResult U_ASSERT_ONLY vResult;
    VkCommandPoolCreateInfo vTransientPoolInfo = {};
    vTransientPoolInfo.sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO;
    vTransientPoolInfo.pNext = nullptr;
    vTransientPoolInfo.queueFamilyIndex = aQueueFamily;
    vTransientPoolInfo.flags = VK_COMMAND_POOL_CREATE_TRANSIENT_BIT;

    vResult = vkCreateCommandPool(aDevice, &vTransientPoolInfo, nullptr, &mTransientPool);
    assert(vResult == VK_SUCCESS);

    VkCommandPoolCreateInfo vNormalPoolInfo = {};
    vNormalPoolInfo.sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO;
    vNormalPoolInfo.pNext = nullptr;
    vNormalPoolInfo.queueFamilyIndex = aQueueFamily;
    vNormalPoolInfo.flags = 0;

    vResult = vkCreateCommandPool(aDevice, &vNormalPoolInfo, nullptr, &mNormalPool);
    assert(vResult == VK_SUCCESS);
}

ArrakisCommandQueueVulkan::~ArrakisCommandQueueVulkan() {
    //TODO destroy command pools
    // if (mDevice != VK_NULL_HANDLE) {
    //     vkDestroyCommandPool(mDevice, mNormalPool, nullptr);
    //     vkDestroyCommandPool(mDevice, mTransientPool, nullptr);
    // }
}

void ArrakisCommandQueueVulkan::setConcurrent(bool aConcurrent) {
    mConcurrent = aConcurrent;
}
bool ArrakisCommandQueueVulkan::isConcurrent() const {
    return mConcurrent;
}

ArrakisCommandQueueVulkan::LockGuard::LockGuard(bool aLock, std::mutex& aMutex)
  : mMutex(aMutex), isLocked(aLock) {
    if (isLocked)
        mMutex.lock();
}
ArrakisCommandQueueVulkan::LockGuard::~LockGuard() {
    if (isLocked)
        mMutex.unlock();
}

void ArrakisCommandQueueVulkan::ManualLock() {
    if (mConcurrent)
        mMutex.lock();
}
void ArrakisCommandQueueVulkan::ManualUnlock() {
    if (mConcurrent)
        mMutex.unlock();
}

VkQueue ArrakisCommandQueueVulkan::ManualGetQueue() {
    return mQueue;
}

VkCommandPool ArrakisCommandQueueVulkan::ManualGetPool() {
    return mNormalPool;
}
VkCommandPool ArrakisCommandQueueVulkan::ManualGetTransitPool() {
    return mTransientPool;
}

// ArrakisCommandQueueVulkan::ArrakisCommandQueueVulkan(ArrakisCommandQueueVulkan&&) {
// }

// ArrakisCommandQueueVulkan& ArrakisCommandQueueVulkan::operator=(ArrakisCommandQueueVulkan&&) {
//     return *this;
// }