#pragma once
#include "RHI/Public/DescriptorPool.h"
#include "RHIVulkan/Private/DeviceVulkan.h"

class DescriptorPoolVulkan : public DescriptorPool
{
  public:
    DescriptorPoolVulkan();
    DescriptorPoolVulkan(const DeviceVulkan* aDevice, uint64_t aSize);

    VkDescriptorPool mPool;
};