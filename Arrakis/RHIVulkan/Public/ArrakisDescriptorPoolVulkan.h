#pragma once
#include "RHI/Public/ArrakisDescriptorPool.h"
#include "RHIVulkan/Private/ArrakisDeviceVulkan.h"

class ArrakisDescriptorPoolVulkan : public ArrakisDescriptorPool
{
  public:
    ArrakisDescriptorPoolVulkan();
    ArrakisDescriptorPoolVulkan(const ArrakisDeviceVulkan* aDevice, uint64_t aSize);

    VkDescriptorPool mPool;
};