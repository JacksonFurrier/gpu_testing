#include "RHIVulkan/Public/ArrakisDescriptorPoolVulkan.h"

//create macro for this
#include <cassert>
#if defined(NDEBUG) && defined(__GNUC__)
#    define U_ASSERT_ONLY __attribute__((unused))
#else
#    define U_ASSERT_ONLY
#endif

ArrakisDescriptorPoolVulkan::ArrakisDescriptorPoolVulkan() : mPool(nullptr) {
}

ArrakisDescriptorPoolVulkan::ArrakisDescriptorPoolVulkan(const ArrakisDeviceVulkan* aDevice,
                                                         uint64_t aSize)
  : mPool(nullptr) {
    VkResult U_ASSERT_ONLY vResult;

    VkDescriptorPoolSize vDescriptorPoolSize = {};
    vDescriptorPoolSize.type = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER_DYNAMIC;
    vDescriptorPoolSize.descriptorCount = aSize;

    VkDescriptorPoolCreateInfo vDescriptorPoolInfo = {};
    vDescriptorPoolInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO;
    vDescriptorPoolInfo.maxSets = aSize;
    vDescriptorPoolInfo.poolSizeCount = 1;
    vDescriptorPoolInfo.pPoolSizes = &vDescriptorPoolSize;

    vResult = vkCreateDescriptorPool(aDevice->GetDevice(), &vDescriptorPoolInfo, nullptr, &mPool);
    assert(vResult == VK_SUCCESS);
}