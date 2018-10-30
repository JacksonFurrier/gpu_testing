#pragma once

#include "RHI/Public/DescriptorSet.h"
#include "RHIVulkan/Public/DescriptorPoolVulkan.h"
#include "RHIVulkan/Public/DescriptorSetLayoutVulkan.h"

class DescriptorSetVulkan : public DescriptorSet
{
  public:
    DescriptorSetVulkan(const DeviceVulkan* aDevice,
                               const DescriptorPoolVulkan* aDescriptorPool,
                               const DescriptorSetLayoutVulkan* aDescSetLayout,
                               uint32_t aDescSetCount);

    ~DescriptorSetVulkan() {}

    VkDescriptorSet getSet() const { return mSet; }

  private:
    VkDescriptorSet mSet;
};