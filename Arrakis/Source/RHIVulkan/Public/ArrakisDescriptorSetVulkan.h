#pragma once
#include <vulkan/vulkan.h>
#include "ArrakisDescriptorSetLayoutVulkan.h"
#include "ArrakisDescriptorPoolVulkan.h"

class ArrakisDescriptorSetVulkan
{
public:
    ArrakisDescriptorSetVulkan(const ArrakisDeviceVulkan* aDevice, const ArrakisDescriptorPoolVulkan& aDescriptorPool,
                               const ArrakisDescriptorSetLayoutVulkan& aDescSetLayout, uint32_t aDescSetCount);

private:
    VkDescriptorSet mSet;
};