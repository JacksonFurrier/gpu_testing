#pragma once
#include <vulkan/vulkan.h>
#include "ArrakisDescriptorSetLayoutVulkan.h"
#include "ArrakisDescriptorPoolVulkan.h"
#include "ArrakisDescriptorSet.h"

class ArrakisDescriptorSetVulkan : public ArrakisDescriptorSet
{
public:
    ArrakisDescriptorSetVulkan(const ArrakisDeviceVulkan* aDevice, const ArrakisDescriptorPoolVulkan* aDescriptorPool,
                               const ArrakisDescriptorSetLayoutVulkan* aDescSetLayout, uint32_t aDescSetCount);

    ~ArrakisDescriptorSetVulkan(){} 

private:
    VkDescriptorSet mSet;
};