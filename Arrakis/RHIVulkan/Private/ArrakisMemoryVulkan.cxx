#include "RHIVulkan/Public/ArrakisMemoryVulkan.h"
#include <cassert>

#if defined(NDEBUG) && defined(__GNUC__)
#    define U_ASSERT_ONLY __attribute__((unused))
#else
#    define U_ASSERT_ONLY
#endif

ArrakisMemoryVulkan::ArrakisMemoryVulkan() : mMemory(nullptr) {
}

void ArrakisMemoryVulkan::Allocate(const ArrakisDeviceVulkan* aDevice,
                                   const VkMemoryRequirements* aMemReq) {
    //initial functionality
    VkResult U_ASSERT_ONLY vResult;

    VkMemoryAllocateInfo vMemoryInfo = {};
    vMemoryInfo.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
    vMemoryInfo.allocationSize = aMemReq->size + aMemReq->alignment;  //hopefully this will work
    vMemoryInfo.memoryTypeIndex =
      findMemoryType(aDevice, aMemReq->memoryTypeBits,
                     VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT);

    vResult = vkAllocateMemory(aDevice->GetDevice(), &vMemoryInfo, nullptr, &mMemory);
    assert(vResult == VK_SUCCESS);
}

uint32_t ArrakisMemoryVulkan::findMemoryType(const ArrakisDeviceVulkan* aDevice,
                                             uint32_t typeFilter,
                                             VkMemoryPropertyFlags properties) const {
    const auto& vMemProperties = aDevice->getMemProperties();
    for (uint32_t i = 0; i < vMemProperties.memoryTypeCount; i++) {
        if ((typeFilter & (1 << i))
            && (vMemProperties.memoryTypes[i].propertyFlags & properties) == properties) {
            return i;
        }
    }
    assert(false);  // TODO
    return 0;
}

void ArrakisMemoryVulkan::Bind(const ArrakisDeviceVulkan* aDevice, const VkBuffer aBuffer,
                               VkDeviceSize aOffset) {
    vkBindBufferMemory(aDevice->GetDevice(), aBuffer, mMemory, aOffset);
}

namespace ArrakisMemory
{
void GetBufferMemoryRequirements(const VkDevice aDevice, const VkBuffer aBuffer,
                                 VkMemoryRequirements* aMemReq) {
    vkGetBufferMemoryRequirements(aDevice, aBuffer, aMemReq);
}

uint32_t FindMemoryType(const ArrakisDeviceVulkan* aDevice, uint32_t aTypeFilter,
                        VkMemoryPropertyFlags aProperties) {
    const auto& vMemProperties = aDevice->getMemProperties();
    for (uint32_t i = 0; i < vMemProperties.memoryTypeCount; i++) {
        if ((aTypeFilter & (1 << i))
            && (vMemProperties.memoryTypes[i].propertyFlags & aProperties) == aProperties) {
            return i;
        }
    }
    assert(false);  // TODO
    return 0;
}
};  // namespace ArrakisMemory

namespace ArrakisImageAllocatorVulkan
{
void GetBufferMemoryRequirements(const VkDevice* aDevice, const VkImage* aImage,
                                 VkMemoryRequirements* aMemReq) {
}
};  // namespace ArrakisImageAllocatorVulkan

namespace ArrakisSparseImageAllocatorVulkan
{
void GetBufferMemoryRequirements(const VkDevice* aDevice, const VkImage* aImage,
                                 VkMemoryRequirements* aMemReq) {
}
};  // namespace ArrakisSparseImageAllocatorVulkan