#pragma once

#include "RHI/Public/CommandQueue.h"
#include "RHIVulkan/Private/DeviceVulkan.h"

#include <mutex>

class CommandQueueVulkan final : public CommandQueue
{
  public:
    CommandQueueVulkan(VkDevice aDevice, VkQueue aQueue, uint32_t aQueueFamily);
    ~CommandQueueVulkan() override;

    CommandQueueVulkan(const CommandQueueVulkan&) = delete;
    CommandQueueVulkan& operator=(const CommandQueueVulkan&) = delete;

    //TODO we could implement these
    CommandQueueVulkan(CommandQueueVulkan&&) = delete;
    CommandQueueVulkan& operator=(CommandQueueVulkan&&) = delete;

    void Execute(CommandBuffer* aBuffer) override;
    void WaitForIdle() override;

    //This is not threadsafe, it shoule only be called when initializing
    void setConcurrent(bool aConcurrent);
    bool isConcurrent() const;

    //These operations should be used when accessing the mQueue directly
    //They only lock if mConcurrent is set to true
    void ManualLock();
    void ManualUnlock();
    //Use them with care
    VkQueue ManualGetQueue();
    VkCommandPool ManualGetPool();
    VkCommandPool ManualGetTransitPool();

  private:
    class LockGuard
    {
        std::mutex& mMutex;
        bool isLocked;

      public:
        LockGuard(bool aLock, std::mutex& aMutex);
        ~LockGuard();
    };
    VkDevice mDevice;
    VkQueue mQueue;
    //Every queue has an own commandpool to support async command buffer creation
    // Command buffers are pre-recorded from here
    VkCommandPool mNormalPool;
    // This is for single time command buffers that are deleted after usage
    VkCommandPool mTransientPool;

    //mutex is used when this true
    bool mConcurrent = false;
    std::mutex mMutex;
};