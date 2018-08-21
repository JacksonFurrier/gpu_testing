#pragma once

#include <queue>  //use namespace std{ class queue; } later
#include "ArrakisDeviceVulkan.h"
#include "ArrakisRHIContext.h"
#include "ArrakisRHIVulkan.h"

class ArrakisCommandQueueVulkan;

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

    void RHIPushEvent() override;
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

    // VkCommandPool getGraphicsPool() const { return mGraphicsPool; }
    // VkCommandPool getComputePool() const { return mComputePool; }
    ArrakisCommandQueueVulkan* GetGlobalComputeQueue() const;

  private:
    struct ArrakisBackbuffer
    {
        uint32_t mImageIndex;

        VkSemaphore mAcquireSemaphore;
        VkSemaphore mRenderSemaphore;
        VkSemaphore mGuiRenderSemaphore;

        VkFence mPresentFence;
    };

    void CreateCommandPool();
    void CreateBackbuffers();

    ArrakisDynamicRHIVulkan* mRHI;
    const ArrakisDeviceVulkan* mDevice;

    union
    {
        std::vector<VkFramebuffer> mFrameBuffers;
        VkFramebuffer mFrameBuffer;
    };

    union
    {
        std::vector<VkRenderPass> mRenderPasses;
        VkRenderPass mRenderPass;
    };

    std::queue<ArrakisBackbuffer> mBackbuffers;
    ArrakisBackbuffer mAcquiredBackbuffer;
    uint32_t mBackbufferCount;

    VkSwapchainKHR mSwapchain;

    // VkCommandPool mGraphicsPool;
    // VkCommandPool mComputePool;

    // VkCommandBuffer mCommandBuffer;  //placeholder for now
    // VkQueue mPresentQueue;
    // VkQueue mComputeQueue;

    ArrakisCommandQueueVulkan* mPresentQueue;

    //This queue is threadsafe, but has extra overhead
    ArrakisCommandQueueVulkan* mGlobalComputeQueue;

    friend class ArrakisDynamicRHIVulkan;
    friend class ArrakisDeviceVulkan;
};
