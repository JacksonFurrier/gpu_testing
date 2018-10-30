#include "RHIVulkan/Public/CommandQueueVulkan.h"

#include <cassert>

#include "RHIVulkan/Public/CommandBufferVulkan.h"

//TODO add an option to wait for buffer to finish
void CommandQueueVulkan::Execute(CommandBuffer* aBuffer) {
    LockGuard vLock(mConcurrent, mMutex);
    auto vBuffer = static_cast<CommandBufferVulkan*>(aBuffer);
    VkSubmitInfo submitInfo = {};
    submitInfo.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
    submitInfo.commandBufferCount = 1;
    submitInfo.pCommandBuffers = &vBuffer->getBuffer();
    vkQueueSubmit(mQueue, 1, &submitInfo, VK_NULL_HANDLE);
}

void CommandQueueVulkan::WaitForIdle() {
    LockGuard vLock(mConcurrent, mMutex);  //Do we need to lock here
    vkQueueWaitIdle(mQueue);
}

CommandQueueVulkan::CommandQueueVulkan(VkDevice aDevice, VkQueue aQueue,
                                                     uint32_t aQueueFamily)
  : CommandQueue(aQueueFamily), mDevice(aDevice), mQueue(aQueue) {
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

CommandQueueVulkan::~CommandQueueVulkan() {
    //TODO destroy command pools
    // if (mDevice != VK_NULL_HANDLE) {
    //     vkDestroyCommandPool(mDevice, mNormalPool, nullptr);
    //     vkDestroyCommandPool(mDevice, mTransientPool, nullptr);
    // }
}

void CommandQueueVulkan::setConcurrent(bool aConcurrent) {
    mConcurrent = aConcurrent;
}
bool CommandQueueVulkan::isConcurrent() const {
    return mConcurrent;
}

CommandQueueVulkan::LockGuard::LockGuard(bool aLock, std::mutex& aMutex)
  : mMutex(aMutex), isLocked(aLock) {
    if (isLocked)
        mMutex.lock();
}
CommandQueueVulkan::LockGuard::~LockGuard() {
    if (isLocked)
        mMutex.unlock();
}

void CommandQueueVulkan::ManualLock() {
    if (mConcurrent)
        mMutex.lock();
}
void CommandQueueVulkan::ManualUnlock() {
    if (mConcurrent)
        mMutex.unlock();
}

VkQueue CommandQueueVulkan::ManualGetQueue() {
    return mQueue;
}

VkCommandPool CommandQueueVulkan::ManualGetPool() {
    return mNormalPool;
}
VkCommandPool CommandQueueVulkan::ManualGetTransitPool() {
    return mTransientPool;
}

// CommandQueueVulkan::CommandQueueVulkan(CommandQueueVulkan&&) {
// }

// CommandQueueVulkan& CommandQueueVulkan::operator=(CommandQueueVulkan&&) {
//     return *this;
// }