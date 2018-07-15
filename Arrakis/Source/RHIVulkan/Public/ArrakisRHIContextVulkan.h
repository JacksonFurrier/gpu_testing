#pragma once

#include "ArrakisRHIVulkan.h"
#include "ArrakisRHIContext.h"
#include "ArrakisDeviceVulkan.h"

class ArrakisRHIContextVulkan final : public ArrakisRHIContext
{
public:

    ArrakisRHIContextVulkan();
    ~ArrakisRHIContextVulkan();

private:

    void CreateCommandPool();

    ArrakisDeviceVulkan* mDevice;

    union{
        std::vector<VkFramebuffer> mFrameBuffers;
        VkFramebuffer mFrameBuffer;
    };

    union{
        std::vector<VkRenderPass> mRenderPasses;
        VkRenderPass mRenderPass;
    };

    VkCommandPool mGraphicsPool;
    VkCommandPool mComputePool;

    ArrakisDynamicRHIVulkan* mRHI;

    friend class ArrakisDynamicRHIVulkan;
    friend class ArrakisDeviceVulkan;
};

