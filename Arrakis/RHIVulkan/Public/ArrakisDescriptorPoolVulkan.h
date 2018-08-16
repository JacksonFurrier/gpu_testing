#pragma once
#include "ArrakisDescriptorPool.h"
#include "ArrakisDeviceVulkan.h"

class ArrakisDescriptorPoolVulkan : public ArrakisDescriptorPool
{
  public:
    ArrakisDescriptorPoolVulkan();
    ArrakisDescriptorPoolVulkan(const ArrakisDeviceVulkan* aDevice, uint64_t aSize);

    VkDescriptorPool mPool;
};