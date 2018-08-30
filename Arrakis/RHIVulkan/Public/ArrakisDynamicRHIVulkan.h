#pragma once

#include <vector>

#include "RHI/Public/ArrakisDynamicRHI.h"
#include "RHIVulkan/Private/ArrakisRHIVulkanPrivate.h"

//why to wrap them in another class?
//Vulkan handles here

class ArrkisViewportVulkan;
class ArrakisDeviceVulkan;
class ArrakisQueueVulkan;
class ArrakisWindow;

class ArrakisDynamicRHIVulkan : public ArrakisDynamicRHI
{
  public:
    ArrakisDynamicRHIVulkan();
    ~ArrakisDynamicRHIVulkan();

    void RHIInit(ArrakisWindow* aWindow) final override;
    void RHIPostInit() final override {}
    void RHIShutdown() final override;

    void InitInstance(ArrakisWindow* aWindow);

    void RHICreateSmaplerState() final override;
    void RHICreateRasterizerState() final override;
    void RHICreateBlendState() final override;
    void RHIDepthStencilState() final override;
    void RHICreateVertexShader() final override;
    void RHICreateTessControlShader() final override;
    void RHICreateTessEvalShader() final override;
    void RHICreateGeometryShader() final override;
    void RHICreatePixelShader() final override;
    void RHICreateFragmentShader() final override;
    void RHICreateComputeShader() final override;
    void RHICreateComputeFence() final override;
    void RHICreateGraphicsPipelineState() final override;

    virtual ArrakisDescriptorSet* RHICreateDescriptorSet(const ArrakisDescriptorPool* aPool,
                                                         const ArrakisDescriptorSetLayout* aLayout,
                                                         const uint32_t aCount) final override;

    ArrakisDescriptorSetLayout* RHICreateDescriptorSetLayout(
      const uint32_t aDescriptorCount, const std::vector<ArrakisBufferType> aTypes,
      const ArrakisShaderStage aStage) final override;

    ArrakisDescriptorPool* RHICreateDescriptorPool(const uint32_t aSize) final override;
    ArrakisDescriptorWrite* RHICreateDescriptorWrite() final override;

    void RHICreateBuffer(const ArrakisBuffer& aBuffer, uint64_t aSize = 0) final override;

    ArrakisBuffer* RHICreateBuffer(const ArrakisBufferType& aType, const uint32_t& aDescriptorIndex,
                                   const uint32_t& aBindingIndex, ArrakisBufferBlock* aBlock,
                                   uint64_t aSize = 0) final override;

    ArrakisBuffer* RHICreateUniformBuffer(const ArrakisBufferType& aType, const uint32_t& aLocation,
                                          ArrakisBufferBlock* aBlock,
                                          uint64_t aSize = 0) final override;
    ArrakisCommandBuffer* RHICreateCommandBuffer(ArrakisCommandQueue* aQueue) final override;

    ArrakisQueueManager* RHIRetriveQueueManager() final override;

    ArrakisPipelineLayout* RHICreatePipelineLayout(
      ArrakisDescriptorSetLayout* aLayout) final override;
    ArrakisPipelineLayout* RHICreatePipelineLayout(
      std::vector<ArrakisDescriptorSetLayout*> aLayouts) final override;

    ArrakisShaderStageInfo* RHICreateShaderStage(
      const ArrakisShaderTransformed* aShader) final override;
    ArrakisShaderStageInfo* RHICreateShaderStage(const char* aSrcPath) final override;
    ArrakisShaderStageInfo* RHICreateShaderStage(std::vector<uint32_t>& aSPIRSource) final override;

    virtual ArrakisPipeline* RHICreatePipeline(
      ArrakisRHIContext* aContext, ArrakisPipeline::PipelineType aType,
      ArrakisPipelineLayout* aLayout,
      const std::vector<ArrakisShaderStageInfo*>& aInfo) final override;

    void RHICreateRenderPass() final override;

    void RHICreateIndexBuffer() final override;
    void RHICreateVertexBuffer() final override;
    void RHICreateSampler() final override;
    void RHICreateTexture() final override;
    void RHICreateTexture3D() final override;
    void RHICreateTexture2D() final override;
    void RHICreateTexture2DArray() final override;
    void RHICreateShaderResourceView() final override;
    void RHIUpdateTexture2D() final override;
    void RHIUpdateTexture3D() final override;

    ArrakisWindow* RHICreateWindow(uint32_t aWidth, uint32_t aHeight, const char* aTitle,
                                   void* aWindow) final override;
    void RHIResizeViewport() final override;
    ArrakisRHIContext* RHISetContext(ArrakisWindow* aWindow) final override;

    void RHISuspendRendering() final override;
    void RHIResumeRendering() final override;
    bool RHIIsRenderingSuspended() final override;
    void RHIGetSupportResolution() final override;
    void RHIExecuteCommandList() final override;

    ArrakisComputeContext* RHIGetDefaultComputeContext() final override;
    ArrakisRenderContext* RHIGetDefaultContext() final override;

  protected:
    VkInstance mInstance;

    std::vector<std::string> mInstanceExtensions;
    std::vector<std::string> mInstanceLayers;

    std::vector<ArrkisViewportVulkan*> mViewports;

    std::vector<ArrakisDeviceVulkan*> mDevices;  //god save us all of vector.
    ArrakisDeviceVulkan* mDevice;

    std::string mApplicationName;

    void CreateInstance(ArrakisWindow* aWindow);
    void LoadVulkanFunctions(VkInstance aInstance) const;
    // void InitGPU(VkDevice aDevice);
    // void InitDevice(VkDevice aDevice);

    static void GetInstanceLayersAndExtensions(std::vector<const char*>& aInstanceExtensions,
                                               std::vector<const char*>& aInstanceLayers);
    //do we want to use pipeline cache

#if VULKAN_HAS_DEBUGGING_ENABLED
    void SetupDebugLayerCallback();
    void RemoveDebugLayerCallback();
#endif

    uint32_t mPresentCount;

    friend class ArrakisRenderContextVulkan;
};

ARRAKISRHI_EXPORT ArrakisDynamicRHI* CreateRHI();