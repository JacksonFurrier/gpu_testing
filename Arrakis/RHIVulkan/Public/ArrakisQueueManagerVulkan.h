#pragma once

#include "RHI/Public/ArrakisQueueManager.h"

#include <mutex>
#include <vector>

#include "Core/Public/UniquePtr.h"
#include "RHIVulkan/Private/ArrakisRHIVulkanPrivate.h"
#include "RHIVulkan/Public/ArrakisCommandQueueVulkan.h"
#include "RHIVulkan/Public/ArrakisConfigurationVulkan.h"

class ArrakisQueueManagerVulkan final : public ArrakisQueueManager
{
  public:
    ArrakisQueueManagerVulkan();
    // ~ArrakisQueueManagerVulkan() override = default;

    void AddQueueFamily(const QueueFamilyData& aFamilyData, uint32_t aQueueCount,
                        uint32_t aFamilyIndex);

    void QueryQueues(VkDevice aDevice);

    uint32_t GetQueueCount(QueueProperties aUsage, bool aConcurrent = false) const override;

    ArrakisCommandQueue* GetCommandQueue(QueueProperties aUsage,
                                         bool aConcurrent = false) const override;
    void ReleaseQueue(ArrakisCommandQueue* aQueue) const override;

  private:
    VkDevice mDevice;
    //std::stack<ArrakisCommandQueue*> mFreeQueues;
    struct QueueFamily
    {
        QueueProperties mProperties;
        uint32_t mIndex;
        std::vector<UniquePtr<ArrakisCommandQueueVulkan>> mQueues;
    };
    std::vector<QueueFamily> mQueueFamilies;
    mutable std::mutex mQueueQueryMutex;
};