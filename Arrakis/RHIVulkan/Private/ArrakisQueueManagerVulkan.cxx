#include "RHIVulkan/Public/ArrakisQueueManagerVulkan.h"

#include <cassert>

#include "RHIVulkan/Public/ArrakisCommandQueueVulkan.h"

ArrakisQueueManagerVulkan::ArrakisQueueManagerVulkan() {
}

ArrakisQueueManagerVulkan::~ArrakisQueueManagerVulkan() {
    if (mDevice != VK_NULL_HANDLE) {  //otherwise, it has not been initialized
        for (auto& family : mQueueFamilies) {
            for (uint32_t i = 0; i < family.mQueues.size(); ++i) {
                delete family.mQueues[i];
            }
        }
    }
}

void ArrakisQueueManagerVulkan::AddQueueFamily(const QueueFamilyData& aFamilyData,
                                               uint32_t aQueueCount, uint32_t aFamilyIndex) {
    assert(aQueueCount > 0);
    mQueueFamilies.push_back(QueueFamily{aFamilyData.mProps, aFamilyIndex,
                                         std::vector<ArrakisCommandQueueVulkan*>(aQueueCount)});
}

void ArrakisQueueManagerVulkan::QueryQueues(VkDevice aDevice) {
    mDevice = aDevice;
    for (auto& family : mQueueFamilies) {
        for (uint32_t i = 0; i < family.mQueues.size(); ++i) {
            VkQueue vQueue;
            vkGetDeviceQueue(aDevice, family.mIndex, i, &vQueue);
            family.mQueues[i] = new ArrakisCommandQueueVulkan(mDevice, vQueue, family.mIndex);

            // This should consider the QueueData
            if (i == 0)
                family.mQueues[i]->setConcurrent(true);
            else
                family.mQueues[i]->setConcurrent(false);
        }
    }
}

uint32_t ArrakisQueueManagerVulkan::GetQueueCount(QueueProperties aUsage, bool aConcurrent) const {
    std::lock_guard<std::mutex> vLock(mQueueQueryMutex);
    //TODO this could be faster
    uint32_t vCount = 0;
    for (auto& family : mQueueFamilies) {
        if ((aUsage & family.mProperties) != aUsage)
            continue;
        for (uint32_t i = 0; i < family.mQueues.size(); ++i) {
            if (aConcurrent && family.mQueues[i]->isConcurrent()) {
                vCount++;
            }
            else if (family.mQueues[i]->GetAssignedCount() == 0) {
                vCount++;
            }
        }
    }
    return vCount;
}

ArrakisCommandQueue* ArrakisQueueManagerVulkan::GetCommandQueue(QueueProperties aUsage,
                                                                bool aConcurrent) const {
    //This could be improved
    // uint32_t vTotal = GetQueueCount(aUsage, false);
    // assert(vTotal > 0);
    // uint32_t vExclusive = GetQueueCount(aUsage, true);
    // uint32_t vConcurrent = vTotal - vExclusive;
    std::lock_guard<std::mutex> vLock(mQueueQueryMutex);
    ArrakisCommandQueueVulkan* ret = nullptr;
    if (!aConcurrent) {
        QueueProperties vBestProps;
        for (auto& family : mQueueFamilies) {
            if ((aUsage & family.mProperties) != aUsage
                || (ret != nullptr && vBestProps <= family.mProperties))
                continue;
            for (uint32_t i = 1; i < family.mQueues.size(); ++i) {  // first one is concurrent
                if (family.mQueues[i]->GetAssignedCount() == 0) {
                    ret = family.mQueues[0];  //0 is concurrent
                    vBestProps = family.mProperties;
                    break;
                }
            }
        }
    }
    if (ret == nullptr) {  //could not find any exlusive queue
        QueueProperties vBestProps;
        for (auto& family : mQueueFamilies) {
            if ((aUsage & family.mProperties) != aUsage)
                continue;
            // Prefer a dedicated queue
            if (ret == nullptr || vBestProps > family.mProperties) {
                ret = family.mQueues[0];  //0 is concurrent
                vBestProps = family.mProperties;
            }
        }
        assert(ret != nullptr && ret->isConcurrent());
    }
    assert(ret != nullptr);  // should not be possible
    ret->Assign();
    return ret;
}

void ArrakisQueueManagerVulkan::ReleaseQueue(ArrakisCommandQueue* aQueue) const {
    aQueue->Release();
}