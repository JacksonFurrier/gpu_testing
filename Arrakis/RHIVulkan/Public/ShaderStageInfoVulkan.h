#pragma once

#include "RHI/Public/ShaderStageInfo.h"
#include "RHI/Public/ShaderTransformed.h"
#include "RHIVulkan/Private/DeviceVulkan.h"

class ShaderStageInfoVulkan : public ShaderStageInfo
{
  public:
    ShaderStageInfoVulkan(DeviceVulkan* aDevice);
    ShaderStageInfoVulkan(DeviceVulkan* aDevice,
                                 const ShaderTransformed* aShader);
    ShaderStageInfoVulkan(DeviceVulkan* aDevice, const char* aSrcPath);
    ShaderStageInfoVulkan(DeviceVulkan* aDevice, std::vector<uint32_t>& aSPIRSource);

    ~ShaderStageInfoVulkan(){};

    const VkPipelineShaderStageCreateInfo getStage() const { return mStage; }

  private:
    VkPipelineShaderStageCreateInfo mStage;
};