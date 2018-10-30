#include "RHIVulkan/Public/DescriptorSetLayoutVulkan.h"
#include <algorithm>
#include <cassert>
#include "RHIVulkan/Public/BufferVulkan.h"  //for type mapping

DescriptorSetLayoutVulkan::DescriptorSetLayoutVulkan(
  const DeviceVulkan* aDevice, const std::vector<BufferType> aTypes,
  const uint32_t aBindingCount, const ShaderStage aStage) {
    std::vector<uint32_t> vDescriptorCounts(aBindingCount);
    std::fill(vDescriptorCounts.begin(), vDescriptorCounts.end(), 1);

    std::vector<VkShaderStageFlags> vStageFlags(aBindingCount);
    std::fill(vStageFlags.begin(), vStageFlags.end(), MapToVulkanShaderStageFlags(aStage));

    std::vector<VkDescriptorType> vDescriptorTypes(aBindingCount);
    for (uint32_t i = 0; i < vDescriptorTypes.size(); ++i) {
        vDescriptorTypes[i] = BufferVulkan::MapToVulkanType(aTypes[i]);
    }

    VkResult U_ASSERT_ONLY vResult;

    std::vector<VkDescriptorSetLayoutBinding> vBindings(vDescriptorCounts.size());
    for (uint32_t i = 0; i < vDescriptorCounts.size(); ++i) {
        VkDescriptorSetLayoutBinding& vLayoutBindings = vBindings[i];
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

VkShaderStageFlags DescriptorSetLayoutVulkan::MapToVulkanShaderStageFlags(
  const ShaderStage aStage) const {
    if (aStage == ShaderStage::COMPUTE) {
        return VK_SHADER_STAGE_COMPUTE_BIT;
    }
    else if (aStage == ShaderStage::VERTEX) {
        return VK_SHADER_STAGE_VERTEX_BIT;
    }
    else if (aStage == ShaderStage::FRAGMENT) {
        return VK_SHADER_STAGE_FRAGMENT_BIT;
    }
    else {
        assert(false);
    }
}