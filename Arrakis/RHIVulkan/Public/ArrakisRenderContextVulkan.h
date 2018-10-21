#pragma once

#include <queue>  //use namespace std{ class queue; } later
#include "Core/Public/UniquePtr.h"
#include "RHI/Public/ArrakisRHIContext.h"
#include "RHIVulkan/Private/ArrakisDeviceVulkan.h"
#include "RHIVulkan/Public/ArrakisDynamicRHIVulkan.h"

class ArrakisCommandQueueVulkan;
class ArrakisCommandBuffer;

class ArrakisRenderContextVulkan final : public ArrakisRenderContext
{
  public:
    ArrakisRenderContextVulkan(ArrakisDynamicRHIVulkan* aRHI);
    ~ArrakisRenderContextVulkan();

    void AcquireBackBuffer();
    void Present();

    void RHIWaitComputeFence() override;
    void RHISetComputeShader() override;
    void RHIDispatchComputeShader(uint32_t aGroupSizeX, uint32_t aGroupSizeY,
                                  uint32_t aGroupSizeZ) const override;
    void RHIDispatchIndirectComputeShader() override;

    void RHISetShaderTexture() override;
    void RHISetShaderSampler() override;
    void RHISetShaderBuffer() override;
    void RHISetShaderParameter() override;

    void RHIPushEvent(ArrakisEvent& aEvent) override;
    void RHIPopEvent() override;
    void RHISubmitCommandsHint() override;  //submission of command buffer to the GPU

    void RHISetMultipleViewports() override;  //TODO:  VR/AR
    void RHICopyToResolveTarget() override;   // Explicitly resolves from readable -> writable
    void RHITransitionResources()
      override;  // Explicit transition from Gfx -> Gfx and Gfx -> Compute

    // For rendering and some interactions with compute
    void RHIBeginFrame() override;
    void RHIEndFrame() override;
    void RHIBeginScene() override;
    void RHIEndScene() override;

    void RHISetStreamSource() override;
    void RHISetRasterizerState() override;

    void RHISetViewPort() override;
    void RHISetStereoViewport() override;  //TODO: VR/AR
    void SetScissorRect() override;

    void RHISetDepthStencilState() override;

    void RHISetBlendState() override;
    void RHISetBlendFactor() override;

    //additional settings
    void RHISetShaderResourceViewParameter() override;

    //setting render targets
    void RHISetRenderTargets() override;
    void RHISetRenderTarget() override;  //Do we really need this?

    void RHISetRenderTargetsAndClear() override;
    void RHISetRenderTargetAndClear() override;

    //target setting functions
    void RHIBindClearMRTValues() override;

    //drawing commands
    void RHIDrawPrimitive() override;
    void RHIDrawPrimitiveIndirect() override;
    void RHIDrawIndexedIndirect() override;
    void RHIDrawIndexedPrimitive() override;
    void RHIDrawIndexedPrimitiveIndirect() override;
    void RHIDrawTriangleList(uint32_t aTriangleCount, ArrakisBuffer* aBuffer) override;
    void RHISetSurface(ArrakisWindow* aWindow) override;
    void RHISetPipeline(ArrakisPipeline* aPipeline) override;

    // VkCommandPool getGraphicsPool() const { return mGraphicsPool; }
    // VkCommandPool getComputePool() const { return mComputePool; }
    ArrakisCommandQueue* RHIGetGlobalComputeQueue() const override;
    ArrakisCommandBuffer* RHIGetFrameCommandBuffer() const override;

    void RHIResizeAllTransientBuffers(ArrakisCommandBuffer* aCommandBuffer,
                                      uint32_t aSize) override;

    VkRenderPass& GetRenderPass() { return mRenderPass; }
    const VkRenderPass& GetRenderPass() const { return mRenderPass; }

  private:
    struct ArrakisBackbuffer
    {
        uint32_t mImageIndex;

        VkSemaphore mAcquireSemaphore;
        VkSemaphore mRenderSemaphore;
        VkSemaphore mGuiRenderSemaphore;

        VkFence mPresentFence;
    };

    VkSurfaceFormatKHR chooseSwapSurfaceFormat(
      const std::vector<VkSurfaceFormatKHR>& aAvailableFormats) const;
    VkPresentModeKHR chooseSwapPresentMode(
      const std::vector<VkPresentModeKHR> aAvailablePresentModes) const;
    VkExtent2D chooseSwapExtent(const VkSurfaceCapabilitiesKHR& vCapabilities,
                                uint32_t aWindowWidth, uint32_t aWindowHeight) const;

    //void CreateCommandPool();
    void CreateBackbuffers();
    void CreateRenderPass(VkFormat aDepthFormat);

    ArrakisDynamicRHIVulkan* mRHI;
    const ArrakisDeviceVulkan* mDevice;

    //union
    //{
    std::vector<VkFramebuffer> mFrameBuffers;
    //    VkFramebuffer mFrameBuffer;
    //};

    union
    {
        std::vector<VkRenderPass> mRenderPasses;
        VkRenderPass mRenderPass;
    };

    std::vector<UniquePtr<ArrakisBuffer>> mTransientBuffers;
    std::queue<ArrakisBackbuffer> mBackbuffers;
    ArrakisBackbuffer mAcquiredBackbuffer;
    uint32_t mBackbufferCount;
    uint32_t mSwapchainSize;

    VkSwapchainKHR mSwapchain = VK_NULL_HANDLE;
    std::vector<VkImage> mSwapChainImages;
    std::vector<VkImageView> mSwapChainImageViews;
    std::vector<VkImage> mSwapChainDepthImages;
    std::vector<VkImageView> mSwapChainDepthImageViews;
    std::vector<VkDeviceMemory> mSwapChainDepthImageMemories;
    VkSurfaceFormatKHR mSurfaceFormat;
    VkPresentModeKHR mPresentMode;
    VkExtent2D mExtent;

    // VkCommandPool mGraphicsPool;
    // VkCommandPool mComputePool;

    // VkCommandBuffer mCommandBuffer;  //placeholder for now
    // VkQueue mPresentQueue;
    // VkQueue mComputeQueue;

    ArrakisCommandQueueVulkan* mPresentQueue;

    //This queue is threadsafe, but has extra overhead
    ArrakisCommandQueueVulkan* mGlobalComputeQueue;

    std::vector<UniquePtr<ArrakisCommandBuffer>> mRenderPassCommandBuffers;
    //ArrakisCommandBuffer* mRenderPassCommandBuffer;
    ArrakisPipeline* mPipeline = nullptr;

    friend class ArrakisDynamicRHIVulkan;
    friend class ArrakisDeviceVulkan;
};
