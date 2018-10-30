#pragma once
#include <vector>
#include "RHIVulkan/Private/DeviceVulkan.h"

namespace Memory
{
void GetBufferMemoryRequirements(
  const VkDevice aDevice, const VkBuffer aBuffer,
  VkMemoryRequirements* aMemReq);  //VkBuffer and VkDevice are already pointers

uint32_t FindMemoryType(const DeviceVulkan* aDevice, uint32_t aTypeFilter,
                        VkMemoryPropertyFlags aProperties);

};  // namespace Memory

namespace ImageAllocatorVulkan
{
void GetBufferMemoryRequirements(const VkDevice* aDevice, const VkImage* aImage,
                                 VkMemoryRequirements* aMemReq);
};

namespace SparseImageAllocatorVulkan
{
void GetBufferMemoryRequirements(const VkDevice* aDevice, const VkImage* aImage,
                                 VkMemoryRequirements* aMemReq);
};

class MemoryVulkan  //TODO support multiple buffers, not just one
{
  public:
    MemoryVulkan();

    void Allocate(const DeviceVulkan* aDevice, const VkMemoryRequirements* aMemReq);

    uint32_t findMemoryType(const DeviceVulkan* aDevice, uint32_t typeFilter,
                            VkMemoryPropertyFlags properties) const;

    void Bind(const DeviceVulkan* aDevice, const VkBuffer aBuffer, VkDeviceSize aOffset);

    VkDeviceMemory GetMemory() const { return mMemory; }

  private:
    VkDeviceMemory mMemory;
};