#pragma once
#include <vulkan/vulkan.h>
#include "ArrakisDeviceVulkan.h"

class ArrakisDescriptorPoolVulkan
{
public:
    ArrakisDescriptorPoolVulkan();
    ArrakisDescriptorPoolVulkan(const ArrakisDeviceVulkan* aDevice, uint64_t aSize);

    VkDescriptorPool mPool;
};