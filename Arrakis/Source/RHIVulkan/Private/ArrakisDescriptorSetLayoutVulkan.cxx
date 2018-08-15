#include "ArrakisDescriptorSetLayoutVulkan.h"
#include "ArrakisBufferVulkan.h"    //for type mapping
#include <algorithm>
#include <cassert>

ArrakisDescriptorSetLayoutVulkan::ArrakisDescriptorSetLayoutVulkan(const ArrakisDeviceVulkan* aDevice, const std::vector<ArrakisBufferType> aTypes, 
                                                                   const uint32_t aBindingCount, const ArrakisShaderStage aStage)
{
    std::vector<uint32_t> vDescriptorCounts(aBindingCount);
    std::fill(vDescriptorCounts.begin(), vDescriptorCounts.end(), 1);

    std::vector<VkShaderStageFlags> vStageFlags(aBindingCount);
    std::fill(vStageFlags.begin(), vStageFlags.end(), MapToVulkanShaderStageFlags(aStage));
    
    std::vector<VkDescriptorType> vDescriptorTypes(aBindingCount);
    for(uint32_t i = 0; i < vDescriptorTypes.size(); ++i)
    {
        vDescriptorTypes[ i ] = ArrakisBufferVulkan::MapToVulkanType(aTypes[i]);
    }

    VkResult U_ASSERT_ONLY vResult;

    std::vector<VkDescriptorSetLayoutBinding> vBindings(vDescriptorCounts.size());
    for (uint32_t i = 0; i < vDescriptorCounts.size(); ++i) {
        VkDescriptorSetLayoutBinding &vLayoutBindings = vBindings[i];
        vLayoutBindings.binding = i;
        vLayoutBindings.descriptorType = vDescriptorTypes[i];
        vLayoutBindings.descriptorCount = vDescriptorCounts[i];
        vLayoutBindings.stageFlags = vStageFlags[i];
    }

    VkDescriptorSetLayoutCreateInfo vLayoutInfo = {};
    vLayoutInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO;
    vLayoutInfo.bindingCount = vBindings.size();
    vLayoutInfo.pBindings = vBindings.data();

    vResult = vkCreateDescriptorSetLayout(aDevice->GetDevice(), &vLayoutInfo, nullptr, &mLayout);
    assert(vResult == VK_SUCCESS);
}

VkShaderStageFlags ArrakisDescriptorSetLayoutVulkan::MapToVulkanShaderStageFlags(const ArrakisShaderStage aStage) const
{
    if(aStage == ArrakisShaderStage::COMPUTE)
    {
        return VK_SHADER_STAGE_COMPUTE_BIT;
    }
}