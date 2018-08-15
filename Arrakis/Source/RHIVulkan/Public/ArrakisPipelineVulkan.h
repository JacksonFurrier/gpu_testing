#pragma once
#include "ArrakisPipeline.h"
#include "ArrakisDeviceVulkan.h"
#include "ArrakisPipelineLayoutVulkan.h"
#include "ArrakisShaderStageInfoVulkan.h"

class ArrakisPipelineVulkan : public ArrakisPipeline
{
public:

    ArrakisPipelineVulkan(ArrakisDeviceVulkan* aDevice, PipelineType aType, ArrakisPipelineLayoutVulkan* aLayout, const std::vector<ArrakisShaderStageInfoVulkan*> &aInfo);

    ~ArrakisPipelineVulkan();
private:
    VkPipeline mPipeline;

    void CreateGraphicsPipeline(ArrakisDeviceVulkan* aDevice, ArrakisPipelineLayoutVulkan* aLayout, const std::vector<ArrakisShaderStageInfoVulkan*> &aInfo);
    void CreateComputePipeline(ArrakisDeviceVulkan* aDevice, ArrakisPipelineLayoutVulkan* aLayout, const std::vector<ArrakisShaderStageInfoVulkan*> &aInfo);
};