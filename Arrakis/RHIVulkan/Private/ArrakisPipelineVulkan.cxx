#include "RHIVulkan/Public/ArrakisPipelineVulkan.h"
#include <cassert>
#include "RHIVulkan/Public/ArrakisPipelineLayoutVulkan.h"
#include "RHIVulkan/Public/ArrakisShaderStageInfoVulkan.h"

ArrakisPipelineVulkan::ArrakisPipelineVulkan(
  ArrakisDeviceVulkan* aDevice, PipelineType aType, ArrakisPipelineLayoutVulkan* aLayout,
  const std::vector<ArrakisShaderStageInfoVulkan*>& aInfo)
  : ArrakisPipeline(aType) {
    if (aType == GRAPHICSPIPELINE) {
        CreateGraphicsPipeline(aDevice, aLayout, aInfo);
    }
    else {
        CreateComputePipeline(aDevice, aLayout, aInfo);
    }
}

ArrakisPipelineVulkan::~ArrakisPipelineVulkan() {
}

void ArrakisPipelineVulkan::CreateGraphicsPipeline(
  ArrakisDeviceVulkan* aDevice, ArrakisPipelineLayoutVulkan* aLayout,
  const std::vector<ArrakisShaderStageInfoVulkan*>& aInfo) {
    //TODO
}

void ArrakisPipelineVulkan::CreateComputePipeline(
  ArrakisDeviceVulkan* aDevice, ArrakisPipelineLayoutVulkan* aLayout,
  const std::vector<ArrakisShaderStageInfoVulkan*>& aInfo) {
    VkResult U_ASSERT_ONLY vResult;

    assert(aInfo.size() == 1);
    VkComputePipelineCreateInfo vPipelineCreateInfo = {};
    vPipelineCreateInfo.sType = VK_STRUCTURE_TYPE_COMPUTE_PIPELINE_CREATE_INFO;
    vPipelineCreateInfo.pNext = nullptr;
    vPipelineCreateInfo.flags = 0;
    vPipelineCreateInfo.stage = aInfo[0]->getStage();
    vPipelineCreateInfo.layout = aLayout->getLayout();

    vResult = vkCreateComputePipelines(aDevice->GetDevice(), VK_NULL_HANDLE, 1,
                                       &vPipelineCreateInfo, nullptr, &mPipeline);
    assert(vResult == VK_SUCCESS);
}
