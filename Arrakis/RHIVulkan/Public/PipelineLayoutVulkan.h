#pragma once

#include <vector>  //remove this later

#include "RHI/Public/PipelineLayout.h"
#include "RHIVulkan/Private/DeviceVulkan.h"
#include "RHIVulkan/Public/DescriptorSetLayoutVulkan.h"

class PipelineLayoutVulkan final : public PipelineLayout
{
  public:
    PipelineLayoutVulkan(DeviceVulkan* aDevice);
    PipelineLayoutVulkan(DeviceVulkan* aDevice,
                                DescriptorSetLayoutVulkan* aLayout);
    PipelineLayoutVulkan(DeviceVulkan* aDevice,
                                std::vector<DescriptorSetLayoutVulkan*> aLayouts);
    PipelineLayoutVulkan(DeviceVulkan* aDevice,
                                std::vector<DescriptorSetLayoutVulkan> aLayouts);

    ~PipelineLayoutVulkan(){};

    const VkPipelineLayout getLayout() const { return mLayout; }

  private:
    VkPipelineLayout mLayout;
};