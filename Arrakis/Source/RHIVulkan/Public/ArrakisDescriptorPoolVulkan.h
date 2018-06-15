#pragma once
#include "ArrakisDeviceVulkan.h"
#include "ArrakisDescriptorPool.h"

class ArrakisDescriptorPoolVulkan : public ArrakisDescriptorPool
{
public:
    ArrakisDescriptorPoolVulkan();
    ArrakisDescriptorPoolVulkan(const ArrakisDeviceVulkan* aDevice, uint64_t aSize);

    VkDescriptorPool mPool;
};