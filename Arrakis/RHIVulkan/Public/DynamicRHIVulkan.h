#pragma once

#include <string>
#include <vector>

#include "Core/Public/UniquePtr.h"
#include "RHI/Public/DynamicRHI.h"
#include "RHIVulkan/export.h"

//why to wrap them in another class?
//Vulkan handles here

class ArrkisViewportVulkan;
class DeviceVulkan;
class QueueVulkan;
class Window;

class ARRAKIS_RHIVULKAN_EXPORT DynamicRHIVulkan : public DynamicRHI
{
  public:
    DynamicRHIVulkan();
    ~DynamicRHIVulkan();

    DynamicRHIVulkan(const DynamicRHIVulkan&) = delete;
    DynamicRHIVulkan& operator=(const DynamicRHIVulkan&) = delete;

    void RHIInit(Window* aWindow) final override;
    void RHIPostInit() final override {}
    void RHIShutdown() final override;

    void InitInstance(Window* aWindow);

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

    virtual DescriptorSet* RHICreateDescriptorSet(const DescriptorPool* aPool,
                                                         const DescriptorSetLayout* aLayout,
                                                         const uint32_t aCount) final override;

    UniquePtr<DescriptorSetLayout> RHICreateDescriptorSetLayout(
      const uint32_t aDescriptorCount, const std::vector<BufferType> aTypes,
      const ShaderStage aStage) final override;

    UniquePtr<DescriptorPool> RHICreateDescriptorPool(const uint32_t aSize) final override;
    UniquePtr<DescriptorWrite> RHICreateDescriptorWrite() final override;

    void RHICreateBuffer(const Buffer& aBuffer, uint64_t aSize = 0) final override;

    UniquePtr<Buffer> RHICreateBuffer(const BufferType& aType,
                                             const uint32_t& aDescriptorIndex,
                                             const uint32_t& aBindingIndex,
                                             BufferBlock* aBlock,
                                             uint64_t aSize = 0) final override;

    UniquePtr<Buffer> RHICreateUniformBuffer(const BufferType& aType,
                                                    const uint32_t& aLocation,
                                                    BufferBlock* aBlock,
                                                    uint64_t aSize = 0) final override;
    UniquePtr<CommandBuffer> RHICreateCommandBuffer(
      CommandQueue* aQueue) final override;

    QueueManager* RHIRetriveQueueManager() final override;

    UniquePtr<PipelineLayout> RHICreatePipelineLayout(
      DescriptorSetLayout* aLayout) final override;
    UniquePtr<PipelineLayout> RHICreatePipelineLayout(
      const std::vector<UniquePtr<DescriptorSetLayout>>& aLayouts) final override;

    UniquePtr<ShaderStageInfo> RHICreateShaderStage(
      const ShaderTransformed* aShader) final override;
    UniquePtr<ShaderStageInfo> RHICreateShaderStage(const char* aSrcPath) final override;
    UniquePtr<ShaderStageInfo> RHICreateShaderStage(
      std::vector<uint32_t>& aSPIRSource) final override;

    virtual UniquePtr<Pipeline> RHICreatePipeline(
      RHIContext* aContext, Pipeline::PipelineType aType,
      PipelineLayout* aLayout,
      std::vector<UniquePtr<ShaderStageInfo>>&& aInfo) final override;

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

    UniquePtr<Window> RHICreateWindow(uint32_t aWidth, uint32_t aHeight, const char* aTitle,
                                             void* aWindow) final override;
    void RHIResizeViewport() final override;
    UniquePtr<RHIContext> RHISetContext(Window* aWindow) final override;

    void RHISuspendRendering() final override;
    void RHIResumeRendering() final override;
    bool RHIIsRenderingSuspended() final override;
    void RHIGetSupportResolution() final override;
    void RHIExecuteCommandList() final override;

    UniquePtr<ComputeContext> RHIGetDefaultComputeContext() final override;
    UniquePtr<RenderContext> RHIGetDefaultContext() final override;

  protected:
    void* mInstance;
    void* mVulkanModule;

    std::vector<std::string> mInstanceExtensions;
    std::vector<std::string> mInstanceLayers;

    std::vector<ArrkisViewportVulkan*> mViewports;

    std::vector<UniquePtr<DeviceVulkan>> mDevices;  //god save us all of vector.
    DeviceVulkan* mDevice;

    std::string mApplicationName;

    void CreateInstance(Window* aWindow);
    void LoadVulkanFunctions(void* aInstance) const;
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

    friend class RenderContextVulkan;
};
