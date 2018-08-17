#pragma once

#include "RHI/Public/ArrakisDescriptorSet.h"
#include "RHIVulkan/Public/ArrakisDescriptorPoolVulkan.h"
#include "RHIVulkan/Public/ArrakisDescriptorSetLayoutVulkan.h"

class ArrakisDescriptorSetVulkan : public ArrakisDescriptorSet
{
  public:
    ArrakisDescriptorSetVulkan(const ArrakisDeviceVulkan* aDevice,
                               const ArrakisDescriptorPoolVulkan* aDescriptorPool,
                               const ArrakisDescriptorSetLayoutVulkan* aDescSetLayout,
                               uint32_t aDescSetCount);

    ~ArrakisDescriptorSetVulkan() {}

    VkDescriptorSet getSet() const { return mSet; }

  private:
    VkDescriptorSet mSet;
};