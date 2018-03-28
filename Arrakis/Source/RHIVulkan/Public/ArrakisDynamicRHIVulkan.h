#pragma once
#include "ArrakisDynamicRHI.h"
#include "ArrakisRHIVulkanPrivate.h"

#include <vector>

//why to wrap them in another class?
//Vulkan handles here

class ArrkisViewportVulkan;
class ArrakisDeviceVulkan;
class ArrakisQueueVulkan;

class ArrakisDynamicRHIVulkan : public ArrakisDynamicRHI
{
public:
     ArrakisDynamicRHIVulkan();
    ~ArrakisDynamicRHIVulkan();

    void RHIInit() override;
    void RHIPostInit() override {}
    void RHIShutdown() override;

    void InitInstance();

    void RHICreateSmaplerState() override;
    void RHICreateRasterizerState() override;
    void RHICreateBlendState() override;
    void RHIDepthStencilState() override;
    void RHICreateVertexShader() override;
    void RHICreateTessControlShader() override;
    void RHICreateTessEvalShader() override;
    void RHICreateGeometryShader() override;
    void RHICreatePixelShader() override;
    void RHICreateFragmentShader() override;
    void RHICreateComputeShader() override;
    void RHICreateComputeFence() override;
    void RHICreateGraphicsPipelineState() override;
    void RHICreateBuffer() override;
    void RHICreateIndexBuffer() override;
    void RHICreateVertexBuffer() override;
    void RHICreateSampler() override;
    void RHICreateTexture() override;
    void RHICreateTexture3D() override;
    void RHICreateTexture2D() override;
    void RHICreateTexture2DArray() override;
    void RHICreateShaderResourceView() override;
    void RHIUpdateTexture2D() override;
    void RHIUpdateTexture3D() override;
    void RHICreateViewport() override;
    void RHIResizeViewport() override;
    void RHISuspendRendering() override;
    void RHIResumeRendering() override;
    bool RHIIsRenderingSuspended() override;
    void RHIGetSupportResolution() override;
    void RHIExecuteCommandList() override;

    ArrakisComputeContext* RHIGetDefaultComputeContext() override;
    ArrakisRenderContext* RHIGetDefaultContext() override;

protected:

    VkInstance mInstance;

    std::vector<std::string> mInstanceExtensions;
    std::vector<std::string> mInstanceLayers;

    std::vector<ArrkisViewportVulkan*> mViewports;

    std::vector<ArrakisDeviceVulkan*> mDevices; //god save us all of vector.
    ArrakisDeviceVulkan* mDevice;

    std::string mApplicationName;
    
    void CreateInstance();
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
};

ARRAKISRHI_EXPORT ArrakisDynamicRHI* CreateRHI();