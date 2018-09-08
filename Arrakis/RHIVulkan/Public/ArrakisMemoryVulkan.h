#pragma once
#include <vector>
#include "RHIVulkan/Private/ArrakisDeviceVulkan.h"

namespace ArrakisMemory
{
void GetBufferMemoryRequirements(
  const VkDevice aDevice, const VkBuffer aBuffer,
  VkMemoryRequirements* aMemReq);  //VkBuffer and VkDevice are already pointers

uint32_t FindMemoryType(const ArrakisDeviceVulkan* aDevice, uint32_t aTypeFilter,
                        VkMemoryPropertyFlags aProperties);

};  // namespace ArrakisMemory

namespace ArrakisImageAllocatorVulkan
{
void GetBufferMemoryRequirements(const VkDevice* aDevice, const VkImage* aImage,
                                 VkMemoryRequirements* aMemReq);
};

namespace ArrakisSparseImageAllocatorVulkan
{
void GetBufferMemoryRequirements(const VkDevice* aDevice, const VkImage* aImage,
                                 VkMemoryRequirements* aMemReq);
};

class ArrakisMemoryVulkan  //TODO support multiple buffers, not just one
{
  public:
    ArrakisMemoryVulkan();

    void Allocate(const ArrakisDeviceVulkan* aDevice, const VkMemoryRequirements* aMemReq);

    uint32_t findMemoryType(const ArrakisDeviceVulkan* aDevice, uint32_t typeFilter,
                            VkMemoryPropertyFlags properties) const;

    void Bind(const ArrakisDeviceVulkan* aDevice, const VkBuffer aBuffer, VkDeviceSize aOffset);

    VkDeviceMemory GetMemory() const { return mMemory; }

  private:
    VkDeviceMemory mMemory;
};