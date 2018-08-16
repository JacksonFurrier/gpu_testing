#pragma once
#include <vector>  //get rid of this shite
#include "ArrakisBuffer.h"
#include "ArrakisDescriptorSetLayout.h"
#include "ArrakisDeviceVulkan.h"
#include "ArrakisShaderTransformed.h"

class ArrakisDescriptorSetLayoutVulkan : public ArrakisDescriptorSetLayout
{
  public:
    ArrakisDescriptorSetLayoutVulkan(const ArrakisDeviceVulkan* aDevice,
                                     const std::vector<ArrakisBufferType> aTypes,
                                     const uint32_t aDescriptorCount,
                                     const ArrakisShaderStage aStage);

    VkShaderStageFlags MapToVulkanShaderStageFlags(
      const ArrakisShaderStage aStage) const;  //might move to a utility namespace

    virtual ~ArrakisDescriptorSetLayoutVulkan() {}

    VkDescriptorSetLayout mLayout;
};