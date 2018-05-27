#include "ArrakisDescriptorSetLayoutVulkan.h"
#include <cassert>

ArrakisDescriptorSetLayoutVulkan::ArrakisDescriptorSetLayoutVulkan(const ArrakisDeviceVulkan* aDevice, const std::vector<VkDescriptorType>& aDescriptorTypes, 
                                                       const std::vector<uint32_t>& aDescriptorCounts, const std::vector<VkShaderStageFlags>& aStageFlags)
{
    VkResult U_ASSERT_ONLY vResult;

    std::vector<VkDescriptorSetLayoutBinding> vBindings(aDescriptorCounts.size());
    for (uint32_t i = 0; i < aDescriptorCounts.size(); ++i) {
        VkDescriptorSetLayoutBinding &vLayoutBindings = vBindings[i];
        vLayoutBindings.binding = i;
        vLayoutBindings.descriptorType = aDescriptorTypes[i];
        vLayoutBindings.descriptorCount = aDescriptorCounts[i];
        vLayoutBindings.stageFlags = aStageFlags[i];
    }


    VkDescriptorSetLayoutCreateInfo vLayoutInfo = {};
    vLayoutInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO;
    vLayoutInfo.bindingCount = vBindings.size();
    vLayoutInfo.pBindings = vBindings.data();

    vResult = vkCreateDescriptorSetLayout(aDevice->GetDevice(), &vLayoutInfo, nullptr, &mLayout);
    assert(vResult == VK_SUCCESS);
}