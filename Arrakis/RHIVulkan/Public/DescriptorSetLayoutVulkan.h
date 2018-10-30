#pragma once

#include <vector>  //get rid of this shite

#include "RHI/Public/Buffer.h"
#include "RHI/Public/DescriptorSetLayout.h"
#include "RHI/Public/ShaderTransformed.h"
#include "RHIVulkan/Private/DeviceVulkan.h"

class DescriptorSetLayoutVulkan : public DescriptorSetLayout
{
  public:
    DescriptorSetLayoutVulkan(const DeviceVulkan* aDevice,
                                     const std::vector<BufferType> aTypes,
                                     const uint32_t aDescriptorCount,
                                     const ShaderStage aStage);

    VkShaderStageFlags MapToVulkanShaderStageFlags(
      const ShaderStage aStage) const;  //might move to a utility namespace

    virtual ~DescriptorSetLayoutVulkan() {}

    VkDescriptorSetLayout mLayout;
};