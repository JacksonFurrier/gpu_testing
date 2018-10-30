#pragma once

#include "RHI/Public/Pipeline.h"
#include "RHIVulkan/Private/DeviceVulkan.h"
#include "RHIVulkan/Public/PipelineLayoutVulkan.h"
#include "RHIVulkan/Public/ShaderStageInfoVulkan.h"

class PipelineVulkan : public Pipeline
{
  public:
    PipelineVulkan(DeviceVulkan* aDevice, RHIContext* aContext,
                          PipelineType aType, PipelineLayoutVulkan* aLayout,
                          std::vector<UniquePtr<ShaderStageInfoVulkan>>&& aInfo);

    ~PipelineVulkan();

    VkPipeline getPipeline() const { return mPipeline; }

  private:
    VkPipeline mPipeline;

    void CreateGraphicsPipeline(DeviceVulkan* aDevice, RHIContext* aContext,
                                PipelineLayoutVulkan* aLayout,
                                std::vector<UniquePtr<ShaderStageInfoVulkan>>&& aInfo);
    void CreateComputePipeline(DeviceVulkan* aDevice, PipelineLayoutVulkan* aLayout,
                               std::vector<UniquePtr<ShaderStageInfoVulkan>>&& aInfo);
};