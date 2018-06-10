#pragma once
#include "ArrakisDeviceVulkan.h"
#include <vulkan/vulkan.h>
#include <vector>

namespace ArrakisBufferAllocatorVulkan
{
    void GetBufferMemoryRequirements(const VkDevice* aDevice, const VkBuffer* aBuffer, VkMemoryRequirements* aMemReq) const;
};

namespace ArrakisImageAllocatorVulkan
{
    void GetBufferMemoryRequirements(const VkDevice* aDevice, const VkImage* aImage, VkMemoryRequirements* aMemReq) const;
};

namespace ArrakisSparseImageAllocatorVulkan
{
    void GetBufferMemoryRequirements(const VkDevice* aDevice, const VkImage* aImage, VkMemoryRequirements* aMemReq) const;
};

class ArrakisMemoryVulkan
{
public:
    ArrakisMemoryVulkan();
    
    void Allocate(const ArrakisDeviceVulkan* aDevice, uint64_t aSize, const std::vector<VkMemoryPropertyFlags>& aMemoryFlags,
                  const VkDeviceSize* aOffset, const VkMemoryRequirements* aMemReq);

private:
    VkDeviceMemory mMemory;
};