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
    ArrakisDeviceVulkan* mDevice;

    union{
        std::vector<VkFramebuffer> mFrameBuffers;
        VkFramebuffer mFrameBuffer;
    };

    union{
        std::vector<VkRenderPass> mRenderPasses;
        VkRenderPass mRenderPass;
    };

    ArrakisDynamicRHI* mRHI;
};

