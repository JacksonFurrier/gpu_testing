#pragma once

//#include <stack>
#include <cstdint>

//#include "ArrakisCommandQueue.h"

class ArrakisCommandQueue;

class ArrakisQueueManager
{
  public:
    enum QueuePropertyFlag
    {
        GRAPHICS_BIT = 1,
        COMPUTE_BIT = 2,
        TRANSFER_BIT = 4
    };
    using QueueProperties = uint8_t;
    struct QueueFamilyData
    {
        QueueProperties mProps;
        uint32_t mNumHighPriorityQueues;
        uint32_t mNumLowPriorityQueues;
    };

    ArrakisQueueManager() = default;
    virtual ~ArrakisQueueManager() = default;

    //in case there are less available queues than threads, concurrent queues can be retrived that are thread safe
    virtual uint32_t GetQueueCount(QueueProperties aUsage, bool aConcurrent = false) const = 0;

    //concurrent = std::mutex is used in queue operatrions to ensure thread safety
    virtual ArrakisCommandQueue* GetCommandQueue(QueueProperties aUsage,
                                                 bool aConcurrent = false) const = 0;
    virtual void ReleaseQueue(ArrakisCommandQueue* aQueue) const = 0;

    //is it a good idea to specify family index as uint32_t? That is vulkan specific
    //virtual void AddQueueFamily(QueueProperties aQueueFamilyProps, uint32_t aQueueCount) = 0;

  private:
    //std::stack<ArrakisCommandQueue*> mFreeQueues;
};