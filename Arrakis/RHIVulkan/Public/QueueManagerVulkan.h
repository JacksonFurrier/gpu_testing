#pragma once

#include "RHI/Public/QueueManager.h"

#include <mutex>
#include <vector>

#include "Core/Public/UniquePtr.h"
#include "RHIVulkan/Private/RHIVulkanPrivate.h"
#include "RHIVulkan/Public/CommandQueueVulkan.h"
#include "RHIVulkan/Public/ConfigurationVulkan.h"

class QueueManagerVulkan final : public QueueManager
{
  public:
    QueueManagerVulkan();
    // ~QueueManagerVulkan() override = default;

    void AddQueueFamily(const QueueFamilyData& aFamilyData, uint32_t aQueueCount,
                        uint32_t aFamilyIndex);

    void QueryQueues(VkDevice aDevice);

    uint32_t GetQueueCount(QueueProperties aUsage, bool aConcurrent = false) const override;

    CommandQueue* GetCommandQueue(QueueProperties aUsage,
                                         bool aConcurrent = false) const override;
    void ReleaseQueue(CommandQueue* aQueue) const override;

  private:
    VkDevice mDevice;
    //std::stack<CommandQueue*> mFreeQueues;
    struct QueueFamily
    {
        QueueProperties mProperties;
        uint32_t mIndex;
        std::vector<UniquePtr<CommandQueueVulkan>> mQueues;
    };
    std::vector<QueueFamily> mQueueFamilies;
    mutable std::mutex mQueueQueryMutex;
};