#pragma once

#define GLM_FORCE_RADIANS
#define GLM_FORCE_DEPTH_ZERO_TO_ONE
#include "glm/glm.hpp"
#include <glm/gtc/matrix_transform.hpp>

#include <vector>
#include <array>
#include <vulkan/vulkan.h>
#include "ArrakisPhotonTracer.h"
#include "ArrakisShaderManagerVulkan.h"
#include "ArrakisRenderContextVulkan.h"

class ArrakisPhotonTracerVulkan : public ArrakisPhotonTracer {
public:

    ArrakisPhotonTracerVulkan(  const ArrakisLightManager &aLightManager, 
                                uint32_t aMaxPhotonCount,
                                bool aVolumeOnly,
                                VkDevice &aDevice, 
                                ArrakisRenderContextVulkan::tPtr aRenderContext,
                                const std::vector<VkMemoryPropertyFlags> *aMemoryFlags);
    virtual ~ArrakisPhotonTracerVulkan();

protected:
    virtual void EmitPhotons(const std::vector<uint32_t> &aDistribution);
    virtual void TracePhotons(uint32_t aNumPhotons);

private:

    const uint32_t NUM_BLOCKS = 3;

    void SetUpVulkan(const std::vector<VkMemoryPropertyFlags>& aMemoryFlags);

    void CreatePipeline();
    void CreatePipelineLayout();
    void CreateShaderStage();
    void CreateCommandPool();
    void CreateDescriptorSetLayout();
    void CreateDescriptorPool();
    void CreateDescriptorSet();
    void CreateBuffers();
    void CreateBufferMemory(const std::vector<VkMemoryPropertyFlags>& aMemoryFlags);

    void WriteDescriptorSet();
    void MakeDescriptorWriteInfo(uint32_t aBinding, VkBuffer aBuffer, VkDescriptorSet aDescriptorSet, VkDescriptorBufferInfo &aDescriptorBufferInfo, VkWriteDescriptorSet &aWriteDescriptorSet) const;

    void ComputeEmission(uint32_t aOffset, uint32_t aCount, uint32_t aLightIndex);

    void WriteLightSources();
    void WritemEmissionParameters(const EmissionParameters &aParams);


    VkDevice mDevice;
    ArrakisShaderManagerVulkan::tPtr mShaderManager;
    ArrakisRenderContextVulkan::tPtr mRenderContext;

    VkCommandPool mCommandPool = VK_NULL_HANDLE;
    VkQueue mComputeQueue;

    VkPipeline mPipeline;
    VkPipelineLayout mPipelineLayout;
    VkPipelineShaderStageCreateInfo mShaderStage;
    VkDescriptorSetLayout mDescriptorSetLayout;
    VkDescriptorPool mDescriptorPool;
    VkDescriptorSet mDescriptorSet;
    VkBuffer mEmissionParamBuffer;
    VkBuffer mPhotonBuffer;
    VkBuffer mLightSourceBuffer;
    VkDeviceMemory mMemory;
    VkDeviceSize mEmissionParamSize;
    VkDeviceSize mPhotonSize;
    VkDeviceSize mLightSourceSize;

    VkDeviceSize mEmissionParamMemOffset;
    VkDeviceSize mPhotonMemOffset;
    VkDeviceSize mLightSourceMemOffset;

};