#pragma once
#include <vector> //get rid of this shite
#include <vulkan/vulkan.h>
#include "ArrakisDeviceVulkan.h"

class ArrakisDescriptorSetLayoutVulkan
{
public:
    ArrakisDescriptorSetLayoutVulkan(const ArrakisDeviceVulkan* aDevice, const std::vector<VkDescriptorType>& aDescriptorTypes, 
                                     const std::vector<uint32_t>& aDescriptorCounts, const std::vector<VkShaderStageFlags>& aStageFlags);

    VkDescriptorSetLayout mLayout;
};