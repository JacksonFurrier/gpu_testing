#include "ArrakisDescriptorSetVulkan.h"
#include <cassert>

ArrakisDescriptorSetVulkan::ArrakisDescriptorSetVulkan(const ArrakisDeviceVulkan* aDevice, const ArrakisDescriptorPoolVulkan* aDescriptorPool,
                                                       const ArrakisDescriptorSetLayoutVulkan* aDescSetLayout, uint32_t aDescSetCount)
{
    VkResult U_ASSERT_ONLY vResult;

    VkDescriptorSetAllocateInfo vSetInfo = {};
    vSetInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO;
    vSetInfo.descriptorPool = aDescriptorPool->mPool;
    vSetInfo.descriptorSetCount = aDescSetCount;
    vSetInfo.pSetLayouts = &aDescSetLayout->mLayout;

    vResult = vkAllocateDescriptorSets(aDevice->GetDevice(), &vSetInfo, &mSet);
    assert(vResult == VK_SUCCESS);
}