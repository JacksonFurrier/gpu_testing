#pragma once

#define GLM_FORCE_RADIANS
#define GLM_FORCE_DEPTH_ZERO_TO_ONE
#include "glm/glm.hpp"
#include <glm/gtc/matrix_transform.hpp>

#include <vector>
#include <algorithm>
#include <limits>
#include <array>
#include <vulkan/vulkan.h>
#include "ArrakisPhotonTracer.h"
#include "ArrakisShaderManagerVulkan.h"
#include "ArrakisRenderContextVulkan.h"

class ArrakisPhotonTracerVulkan : public ArrakisPhotonTracer {
public:

    ArrakisPhotonTracerVulkan(  const ArrakisLightManager &aLightManager, 
                                const ArrakisMeshManager &aMeshManager,
                                const ArrakisVolumeData &aVolume,
                                uint32_t aMaxPhotonCount,
                                bool aVolumeOnly,
                                VkDevice &aDevice, 
                                ArrakisRenderContextVulkan::tPtr aRenderContext,
                                const std::vector<VkMemoryPropertyFlags> *aMemoryFlags,
                                VkBuffer aInnerVolumeBuffer,
                                VkBuffer aLeafVolumeBuffer,
                                VkBuffer aMaterialBuffer,
                                const VkPipelineVertexInputStateCreateInfo &aVertexInputInfo,
                                const VkPipelineInputAssemblyStateCreateInfo &aInputAssemblyInfo);
    virtual ~ArrakisPhotonTracerVulkan();

    void SetVertexInfo(const VkDeviceSize &aVertexbufferOffset, VkBuffer &aVertexBuffer, VkBuffer &aIndexBuffer, const VkIndexType &aIndexType);
    void SetVertices(uint32_t aIndexCount, uint32_t aInstanceCount, uint32_t aFirstIndex, int32_t aVertexOffset, uint32_t aFirstInstance);


    void GetPhotonmapBuffer(VkBuffer &buffer, VkDeviceSize &offset, VkDeviceSize &memsize);
    void GetCacheBuffer(VkBuffer &buffer, VkDeviceSize &offset, VkDeviceSize &memsize);

protected:
    virtual void EmitPhotons(const std::vector<uint32_t> &aDistribution);
    virtual void TracePhotons(uint32_t aNumPhotons, std::vector<TraceData> *aBuffer);
    virtual void CreateVisibilityMap();
    virtual void BuildBalanced3DTree(uint32_t aNumPhotons);
    virtual void BakeLight(uint32_t aCount);

private:

    void BuildBalanced3DTree(std::vector<TraceData> &aBuffer, uint32_t aBegin, uint32_t aEnd, const glm::vec3 &domainMin, const glm::vec3 &domainMax) const;        //Pre-order!!!
    int32_t UnLoopTree(std::vector<TraceData> &aBuffer, int32_t aIndex);

    struct CameraData {
        glm::mat4 projection;
        glm::mat4 model;
        glm::vec4 campos;
        glm::vec4 nearlimit;

        CameraData() {}
        CameraData(const glm::mat4 &aProjection, const glm::mat4 &aModel, const glm::vec4 &aCampos, glm::vec4 aNear) :
            projection(aProjection),
            model(aModel),
            campos(aCampos),
            nearlimit(aNear) {}
    };

    struct BitMapParams {
        glm::uvec4 srcDimOffset;
	    glm::uvec4 dstDimOffset;

        BitMapParams() {}
        BitMapParams(const glm::uvec4 &aSrcDimOffset, const glm::uvec4 &aDstDimOffset) :
            srcDimOffset(aSrcDimOffset),
            dstDimOffset(aDstDimOffset) {}
    };

    const uint32_t NUM_BLOCKS_EMIT = 4;
    const uint32_t NUM_BLOCKS_TRACE = 7;
    const uint32_t NUM_BLOCKS_VISMAP = 2;
    const uint32_t NUM_BLOCKS_VMBUILDER = 2;
    const uint32_t NUM_BLOCKS_LIGHTMAP = 2;
    const uint32_t mVMapWidth = 32;        // 2^n;  mVMapWidth = mVMapHeight
    const uint32_t mVMapHeight = 32;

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
    void CreateRenderPasses();
    void CreateFrameBuffers(const std::vector<VkMemoryPropertyFlags>& aMemoryFlags);

    void BuildVMap(int aSideIndex);

    void WriteDescriptorSet();
    void MakeDescriptorWriteInfo(uint32_t aBinding, VkBuffer aBuffer, VkDescriptorSet aDescriptorSet, VkDescriptorBufferInfo &aDescriptorBufferInfo, VkWriteDescriptorSet &aWriteDescriptorSet) const;

    void ComputeEmission(uint32_t aOffset, uint32_t aCount, uint32_t aLightIndex);

    void WriteLightSources();
    void WriteRandom();
    void WritemEmissionParameters(const EmissionParameters &aParams);
    void WriteCameraParameters(const CameraData& aCamData);
    void WriteVMBitDim(const glm::uvec4 &aData);
    void WriteVMBitParam(const BitMapParams &aData);
    void WriteTracerVertices(const std::vector<TracerVertex> &aVertices);
    void WriteIGPositions();

    void RunCumputeShader(VkPipeline &aPipeline, VkPipelineLayout &aPipelineLayout, VkDescriptorSet &aDescriptorSet, uint32_t aWorkgroupX, uint32_t aWorkgroupY, uint32_t aWorkgroupZ, uint32_t aNumblocks);

    void CreatePipeline(VkPipeline &aPipeline, VkPipelineLayout &aPipelineLayout, VkPipelineShaderStageCreateInfo &aShaderStage);
    void CreatePipelineLayout(VkPipelineLayout &aPipelineLayout, const std::vector<VkDescriptorSetLayout> &aDescriptorSetLayouts);
    void CreateShaderStage(std::string aEmissionShader, VkPipelineShaderStageCreateInfo &aShaderStage);
    void CreateDescriptorSetLayout(VkDescriptorSetLayout &aDescriptorSetLayout, const std::vector<uint32_t> &aDescriptorCounts, const std::vector<VkShaderStageFlags> &aStageFlags);
    void CreateDescriptorSet(VkDescriptorSet &aDescriptorSet, VkDescriptorSetLayout &aDescriptorSetLayout, uint32_t aDescriptorScount);
    void CreateBuffer(VkBuffer &aBuffer, VkDeviceSize aSize);
    void CreateBufferMemory(const std::vector<VkMemoryPropertyFlags>& aMemoryFlags, const std::vector<VkBuffer> &aBuffers, const std::vector<VkDeviceSize*> &aOffsets);
    void CreateImageMemory(const std::vector<VkMemoryPropertyFlags>& aMemoryFlags, const std::vector<VkImage> &aImages, std::vector<VkDeviceSize> &aOffsets, VkDeviceMemory &aMemory);
    void CreateRenderPass(VkRenderPass &aRenderPass);
    void RenderVisibilityMap(VkFramebuffer &aFramebuffer);
    void CreateGraphicsPipeline(VkPipeline &aPipeline, VkPipelineLayout &aPipelineLayout, VkRenderPass &aRenderPass, const std::vector<VkPipelineShaderStageCreateInfo> &aShaderStages, const VkPipelineVertexInputStateCreateInfo &aVertexInputInfo, const VkPipelineInputAssemblyStateCreateInfo &aInputAssemblyInfo);
    void CreateFrameBuffer(VkRenderPass &aRenderPass, VkFramebuffer &aFrameBuffer, VkImageView &aColorView, VkImageView &aDepthView, uint32_t aWidth, uint32_t aHeight);
    void CreateImageView(VkImage aImage, VkFormat aFormat, VkImageAspectFlags aAspectFlags, VkImageView &aImageView);
    void CreateImage(uint32_t aWidth, uint32_t aHeight, VkFormat aFormat, VkImageTiling aTiling, VkImageUsageFlags aUsage, VkImage& aImage);
    glm::vec3 GetLightDirection(const ArrakisLightManager::PointLight &aLight) const;


    VkDevice mDevice;
    ArrakisShaderManagerVulkan::tPtr mShaderManager;
    ArrakisRenderContextVulkan::tPtr mRenderContext;

    VkCommandPool mCommandPool = VK_NULL_HANDLE;
    VkCommandPool mGraphicsCommandPool = VK_NULL_HANDLE;
    VkQueue mComputeQueue;
    VkQueue mGraphicsQueue;

    VkPipeline mEmitPipeline;
    VkPipelineLayout mEmitPipelineLayout;
    VkPipeline mTracePipeline;
    VkPipelineLayout mTracePipelineLayout;
    VkPipeline mVisibilityMapPipeline;
    VkPipelineLayout mVisibilityMapPipelineLayout;
    VkPipeline mVMapBuilderPipeline;
    VkPipelineLayout mVMapBuilderPipelineLayout;
    VkPipeline mLightMapPipeline;
    VkPipelineLayout mLightMapPipelineLayout;
    VkPipelineShaderStageCreateInfo mEmitShaderStage;
    VkPipelineShaderStageCreateInfo mTraceShaderStage;
    VkPipelineShaderStageCreateInfo mVMapVertexShaderStage;
    VkPipelineShaderStageCreateInfo mVMapFragmentShaderStage;
    VkPipelineShaderStageCreateInfo mVMapBuilderShaderStage;
    VkPipelineShaderStageCreateInfo mLightMapShaderStage;
    VkDescriptorSetLayout mEmitDescriptorSetLayout;
    VkDescriptorSetLayout mTraceDescriptorSetLayout;
    VkDescriptorSetLayout mVisibilityMapDescriptorSetLayout;
    VkDescriptorSetLayout mVMapBuilderDescriptorSetLayout;
    VkDescriptorSetLayout mLightMapDescriptorSetLayout;
    VkDescriptorPool mDescriptorPool;
    VkDescriptorSet mEmitDescriptorSet;
    VkDescriptorSet mTraceDescriptorSet;
    VkDescriptorSet mVisibilityMapDescriptorSet;
    VkDescriptorSet mVMapBuilderDescriptorSet;
    VkDescriptorSet mLightMapDescriptorSet;
    VkBuffer mEmissionParamBuffer;
    VkBuffer mPhotonBuffer;
    VkBuffer mLightSourceBuffer;
    VkBuffer mInnerVolumeBuffer;
    VkBuffer mLeafVolumeBuffer;
    VkBuffer mTraceBuffer;
    VkBuffer mVMapBuffer;
    VkBuffer mVMBitStageBuffer;
    VkBuffer mVMBitParamBuffer;
    VkBuffer mTracerVertices;
    VkBuffer mRandomBuffer;
    VkBuffer mMaterialBuffer;
    VkBuffer mIGBuffer;
    VkDeviceMemory mMemory;
    VkDeviceSize mEmissionParamSize;
    VkDeviceSize mPhotonSize;
    VkDeviceSize mLightSourceSize;
    VkDeviceSize mTraceSize;
    VkDeviceSize mVMapSize;
    VkDeviceSize mVMBitSize;
    VkDeviceSize mTracerVerticesSize;
    VkDeviceSize mRandomSize;
    VkDeviceSize mIGSize;
    uint32_t  mVMBitCount_perSide;
    VkDeviceSize mVMBitParamSize;

    VkDeviceSize mEmissionParamMemOffset;
    VkDeviceSize mPhotonMemOffset;
    VkDeviceSize mLightSourceMemOffset;
    VkDeviceSize mTraceMemOffset;
    VkDeviceSize mVMapMemOffset;
    VkDeviceSize mVMBitMemOffset;
    VkDeviceSize mVMBitParamMemOffset;
    VkDeviceSize mTracerVerticesMemOffset;
    VkDeviceSize mRandomOffset;
    VkDeviceSize mIGOffset;


    VkRenderPass mLightCameraRenderPass;
    std::vector<VkFramebuffer> mLightFrameBuffers; //use only one frame buffer later, now it is good for testing
    std::vector<VkImageView> mLightImageViews;
    std::vector<VkImage> mLightImages;
    std::vector<VkDeviceSize> mLightOffsets;
    VkDeviceMemory mLightFrameMemory;

    VkDeviceSize mVertexbufferOffset;
    VkBuffer *mVertexBuffer;
    VkBuffer *mIndexBuffer;
    VkIndexType mIndexType;
    uint32_t mIndexCount;
    uint32_t mInstanceCount;
    uint32_t mFirstIndex;
    int32_t mVertexOffset;
    uint32_t mFirstInstance;

    const VkPipelineVertexInputStateCreateInfo &mVertexInputInfo;
    const VkPipelineInputAssemblyStateCreateInfo &mInputAssemblyInfo;
};