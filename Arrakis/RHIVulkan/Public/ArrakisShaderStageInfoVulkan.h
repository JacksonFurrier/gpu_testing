#pragma once

#include "ArrakisDeviceVulkan.h"
#include "ArrakisShaderStageInfo.h"
#include "ArrakisShaderTransformed.h"

class ArrakisShaderStageInfoVulkan : public ArrakisShaderStageInfo
{
  public:
    ArrakisShaderStageInfoVulkan(ArrakisDeviceVulkan* aDevice);
    ArrakisShaderStageInfoVulkan(ArrakisDeviceVulkan* aDevice,
                                 const ArrakisShaderTransformed* aShader);
    ArrakisShaderStageInfoVulkan(ArrakisDeviceVulkan* aDevice, const char* aSrcPath);
    ArrakisShaderStageInfoVulkan(ArrakisDeviceVulkan* aDevice, std::vector<uint32_t>& aSPIRSource);

    ~ArrakisShaderStageInfoVulkan(){};

    const VkPipelineShaderStageCreateInfo getStage() const { return mStage; }

  private:
    VkPipelineShaderStageCreateInfo mStage;
};