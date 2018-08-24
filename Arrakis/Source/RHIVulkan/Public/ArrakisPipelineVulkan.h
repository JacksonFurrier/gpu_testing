#pragma once
#include "ArrakisDeviceVulkan.h"
#include "ArrakisPipeline.h"
#include "ArrakisPipelineLayoutVulkan.h"
#include "ArrakisShaderStageInfoVulkan.h"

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