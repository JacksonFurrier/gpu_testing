#pragma once

#include <vector>  //remove this later

#include "RHI/Public/ArrakisPipelineLayout.h"
#include "RHIVulkan/Private/ArrakisDeviceVulkan.h"
#include "RHIVulkan/Public/ArrakisDescriptorSetLayoutVulkan.h"

class ArrakisPipelineLayoutVulkan final : public ArrakisPipelineLayout
{
  public:
    ArrakisPipelineLayoutVulkan(ArrakisDeviceVulkan* aDevice);
    ArrakisPipelineLayoutVulkan(ArrakisDeviceVulkan* aDevice,
                                ArrakisDescriptorSetLayoutVulkan* aLayout);
    ArrakisPipelineLayoutVulkan(ArrakisDeviceVulkan* aDevice,
                                std::vector<ArrakisDescriptorSetLayoutVulkan*> aLayouts);
    ArrakisPipelineLayoutVulkan(ArrakisDeviceVulkan* aDevice,
                                std::vector<ArrakisDescriptorSetLayoutVulkan> aLayouts);

    ~ArrakisPipelineLayoutVulkan(){};

    const VkPipelineLayout getLayout() const { return mLayout; }

  private:
    VkPipelineLayout mLayout;
};