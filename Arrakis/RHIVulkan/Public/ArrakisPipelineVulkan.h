#pragma once

#include "RHI/Public/ArrakisPipeline.h"
#include "RHIVulkan/Private/ArrakisDeviceVulkan.h"
#include "RHIVulkan/Public/ArrakisPipelineLayoutVulkan.h"
#include "RHIVulkan/Public/ArrakisShaderStageInfoVulkan.h"

class ArrakisPipelineVulkan : public ArrakisPipeline
{
  public:
    ArrakisPipelineVulkan(ArrakisDeviceVulkan* aDevice, ArrakisRHIContext* aContext,
                          PipelineType aType, ArrakisPipelineLayoutVulkan* aLayout,
                          const std::vector<ArrakisShaderStageInfoVulkan*>& aInfo);

    ~ArrakisPipelineVulkan();

    VkPipeline getPipeline() const { return mPipeline; }

  private:
    VkPipeline mPipeline;

    void CreateGraphicsPipeline(ArrakisDeviceVulkan* aDevice, ArrakisRHIContext* aContext,
                                ArrakisPipelineLayoutVulkan* aLayout,
                                const std::vector<ArrakisShaderStageInfoVulkan*>& aInfo);
    void CreateComputePipeline(ArrakisDeviceVulkan* aDevice, ArrakisPipelineLayoutVulkan* aLayout,
                               const std::vector<ArrakisShaderStageInfoVulkan*>& aInfo);
};