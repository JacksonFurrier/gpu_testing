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
    void InitBackbuffers();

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

    VkSwapchainKHR mSwapchain;

    VkCommandPool mGraphicsPool;
    VkCommandPool mComputePool;

    friend class ArrakisDynamicRHIVulkan;
    friend class ArrakisDeviceVulkan;
};

