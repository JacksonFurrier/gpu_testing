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
                                const std::vector<VkMemoryPropertyFlags> *aMemoryFlags,
                                VkBuffer aVolumeBuffer);
    virtual ~ArrakisPhotonTracerVulkan();

protected:
    virtual void EmitPhotons(const std::vector<uint32_t> &aDistribution);
    virtual void TracePhotons(uint32_t aNumPhotons);

private:

    const uint32_t NUM_BLOCKS_EMIT = 3;
    const uint32_t NUM_BLOCKS_TRACE = 3;

    void SetUpVulkan(const std::vector<VkMemoryPropertyFlags>& aMemoryFlags);

    void CreatePipelines();
    void CreatePipelineLayouts();
    void CreateShaderStages();
    void CreateCommandPool();
    void CreateDescriptorSetLayouts();
    void CreateDescriptorPool();
    void CreateDescriptorSets();
    void CreateBuffers();
    void CreateBufferMemories(const std::vector<VkMemoryPropertyFlags>& aMemoryFlags);

    void WriteDescriptorSet();
    void MakeDescriptorWriteInfo(uint32_t aBinding, VkBuffer aBuffer, VkDescriptorSet aDescriptorSet, VkDescriptorBufferInfo &aDescriptorBufferInfo, VkWriteDescriptorSet &aWriteDescriptorSet) const;

    void ComputeEmission(uint32_t aOffset, uint32_t aCount, uint32_t aLightIndex);

    void WriteLightSources();
    void WritemEmissionParameters(const EmissionParameters &aParams);

    void RunCumputeShader(VkPipeline &aPipeline, VkPipelineLayout &aPipelineLayout, VkDescriptorSet &aDescriptorSet, uint32_t aWorkgroupX, uint32_t aWorkgroupY, uint32_t aWorkgroupZ, uint32_t aNumblocks);

    void CreatePipeline(VkPipeline &aPipeline, VkPipelineLayout &aPipelineLayout, VkPipelineShaderStageCreateInfo &aShaderStage);
    void CreatePipelineLayout(VkPipelineLayout &aPipelineLayout, const std::vector<VkDescriptorSetLayout> &aDescriptorSetLayouts);
    void CreateShaderStage(std::string aEmissionShader, VkPipelineShaderStageCreateInfo &aShaderStage);
    void CreateDescriptorSetLayout(VkDescriptorSetLayout &aDescriptorSetLayout, const std::vector<uint32_t> &aDescriptorCounts);
    void CreateDescriptorSet(VkDescriptorSet &aDescriptorSet, VkDescriptorSetLayout &aDescriptorSetLayout, uint32_t aDescriptorScount);
    void CreateBuffer(VkBuffer &aBuffer, VkDeviceSize aSize);
    void CreateBufferMemory(const std::vector<VkMemoryPropertyFlags>& aMemoryFlags, const std::vector<VkBuffer> &aBuffers, const std::vector<VkDeviceSize*> &aOffsets);


    VkDevice mDevice;
    ArrakisShaderManagerVulkan::tPtr mShaderManager;
    ArrakisRenderContextVulkan::tPtr mRenderContext;

    VkCommandPool mCommandPool = VK_NULL_HANDLE;
    VkQueue mComputeQueue;

    VkPipeline mEmitPipeline;
    VkPipelineLayout mEmitPipelineLayout;
    VkPipeline mTracePipeline;
    VkPipelineLayout mTracePipelineLayout;
    VkPipelineShaderStageCreateInfo mEmitShaderStage;
    VkPipelineShaderStageCreateInfo mTraceShaderStage;
    VkDescriptorSetLayout mEmitDescriptorSetLayout;
    VkDescriptorSetLayout mTraceDescriptorSetLayout;
    VkDescriptorPool mDescriptorPool;
    VkDescriptorSet mEmitDescriptorSet;
    VkDescriptorSet mTraceDescriptorSet;
    VkBuffer mEmissionParamBuffer;
    VkBuffer mPhotonBuffer;
    VkBuffer mLightSourceBuffer;
    VkBuffer mVolumeBuffer;
    VkBuffer mTraceBuffer;
    VkDeviceMemory mMemory;
    VkDeviceSize mEmissionParamSize;
    VkDeviceSize mPhotonSize;
    VkDeviceSize mLightSourceSize;
    VkDeviceSize mTraceSize;

    VkDeviceSize mEmissionParamMemOffset;
    VkDeviceSize mPhotonMemOffset;
    VkDeviceSize mLightSourceMemOffset;
    VkDeviceSize mTraceMemOffset;

};