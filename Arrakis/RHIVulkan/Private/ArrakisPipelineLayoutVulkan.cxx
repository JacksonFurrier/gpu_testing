#include "RHIVulkan/Public/ArrakisPipelineLayoutVulkan.h"

#include <algorithm>
#include <cassert>

#if defined(NDEBUG) && defined(__GNUC__)
#    define U_ASSERT_ONLY __attribute__((unused))
#else
#    define U_ASSERT_ONLY
#endif

ArrakisPipelineLayoutVulkan::ArrakisPipelineLayoutVulkan(
  ArrakisDeviceVulkan* aDevice, ArrakisDescriptorSetLayoutVulkan* aLayout) {
    VkResult U_ASSERT_ONLY vResult;

    VkPipelineLayoutCreateInfo vPipelineLayoutInfo = {};
    vPipelineLayoutInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
    vPipelineLayoutInfo.setLayoutCount = 0;
    vPipelineLayoutInfo.pSetLayouts = nullptr;

    vResult = vkCreatePipelineLayout(aDevice->GetDevice(), &vPipelineLayoutInfo, nullptr, &mLayout);
    assert(vResult == VK_SUCCESS);
}

ArrakisPipelineLayoutVulkan::ArrakisPipelineLayoutVulkan(
  ArrakisDeviceVulkan* aDevice, std::vector<ArrakisDescriptorSetLayoutVulkan*> aLayouts) {
    VkResult U_ASSERT_ONLY vResult;

    VkPipelineLayoutCreateInfo vPipelineLayoutInfo = {};
    vPipelineLayoutInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
    std::vector<VkDescriptorSetLayout> vLayouts(aLayouts.size());
    std::transform(aLayouts.begin(), aLayouts.end(), vLayouts.begin(),
                   [](auto l) -> VkDescriptorSetLayout { return l->mLayout; });
    vPipelineLayoutInfo.setLayoutCount = vLayouts.size();
    vPipelineLayoutInfo.pSetLayouts = vLayouts.data();

    vResult = vkCreatePipelineLayout(aDevice->GetDevice(), &vPipelineLayoutInfo, nullptr, &mLayout);
    assert(vResult == VK_SUCCESS);
}

ArrakisPipelineLayoutVulkan::ArrakisPipelineLayoutVulkan(
  ArrakisDeviceVulkan* aDevice, std::vector<ArrakisDescriptorSetLayoutVulkan> aLayouts) {
    VkResult U_ASSERT_ONLY vResult;

    VkPipelineLayoutCreateInfo vPipelineLayoutInfo = {};
    vPipelineLayoutInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
    vPipelineLayoutInfo.setLayoutCount = aLayouts.size();
    vPipelineLayoutInfo.pSetLayouts = &aLayouts[0].mLayout;  //hacky-wacky

    vResult = vkCreatePipelineLayout(aDevice->GetDevice(), &vPipelineLayoutInfo, nullptr, &mLayout);
    assert(vResult == VK_SUCCESS);
}