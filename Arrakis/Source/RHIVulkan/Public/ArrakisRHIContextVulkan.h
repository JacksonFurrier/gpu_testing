#pragma once

#include "ArrakisRHIVulkan.h"
#include "ArrakisRHIContext.h"
#include "ArrakisDeviceVulkan.h"
#include <queue> //use namespace std{ class queue; } later

class ArrakisRHIContextVulkan final : public ArrakisRHIContext
{
public:

    ArrakisRHIContextVulkan();
    ~ArrakisRHIContextVulkan();

    void AcquireBackBuffer();
    void Present();
    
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

    union{
        std::vector<VkFramebuffer> mFrameBuffers;
        VkFramebuffer mFrameBuffer;
    };

    union{
        std::vector<VkRenderPass> mRenderPasses;
        VkRenderPass mRenderPass;
    };

    std::queue<ArrakisBackbuffer> mBackbuffers;
    ArrakisBackbuffer mAcquiredBackbuffer;
    uint32_t mBackbufferCount;

    VkSwapchainKHR mSwapchain;

    VkCommandPool mGraphicsPool;
    VkCommandPool mComputePool;

    friend class ArrakisDynamicRHIVulkan;
    friend class ArrakisDeviceVulkan;
};

