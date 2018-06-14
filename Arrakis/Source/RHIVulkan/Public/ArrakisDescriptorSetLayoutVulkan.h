#pragma once
#include <vector> //get rid of this shite
#include <vulkan/vulkan.h>
#include "ArrakisDeviceVulkan.h"
#include "ArrakisShaderTransformed.h"
#include "ArrakisBuffer.h"
#include "ArrakisDescriptorSetLayout.h"

class ArrakisDescriptorSetLayoutVulkan : public ArrakisDescriptorSetLayout
{
public:
    ArrakisDescriptorSetLayoutVulkan(const ArrakisDeviceVulkan* aDevice, const std::vector<ArrakisBufferType> aTypes, 
                                     const uint32_t aDescriptorCount, const ArrakisShaderStage aStage);

    VkShaderStageFlags MapToVulkanShaderStageFlags(const ArrakisShaderStage aStage) const; //might move to a utility namespace

    VkDescriptorType MapToVulkanType(const ArrakisBufferType aType) const;


    virtual ~ArrakisDescriptorSetLayoutVulkan(){}

    VkDescriptorSetLayout mLayout;
};