#pragma once

#define GLM_FORCE_RADIANS
#define GLM_FORCE_DEPTH_ZERO_TO_ONE
#include "glm/glm.hpp"
#include <glm/gtc/matrix_transform.hpp>

#include <vector>
#include <vulkan/vulkan.h>
#include "ArrakisPhotonTracer.h"
#include "ArrakisShaderManagerVulkan.h"

class ArrakisPhotonTracerVulkan : public ArrakisPhotonTracer {
public:

    ArrakisPhotonTracerVulkan(uint32_t aMaxPhotonCount, bool aVolumeOnly, VkDevice &aDevice);
    virtual ~ArrakisPhotonTracerVulkan();

protected:
    virtual void EmitPhotons(const std::vector<uint32_t> &aDistribution, const ArrakisLightManager &aLightManager);
    virtual void TracePhotons(uint32_t aNumPhotons);

private:
    void SetUpVulkan();

    //void CreateRenderPass();
    void CreatePipeline();
    void CreatePipelineLayout();
    void CreateShaderStage();

    void ComputeEmission(uint32_t aOffset, uint32_t aCount, uint32_t aLightIndex);


    const VkDevice &mDevice;
    ArrakisShaderManagerVulkan::tPtr mShaderManager;


    //VkRenderPass mRenderPass;
    VkPipeline mPipeline;
    VkPipelineLayout mPipelineLayout;
    VkPipelineShaderStageCreateInfo mShaderStage;

};