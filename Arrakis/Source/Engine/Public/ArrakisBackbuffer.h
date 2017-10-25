#pragma once
#include <memory>
#include <vulkan/vulkan.h>

struct ArrakisBackbuffer {
    typedef std::shared_ptr<ArrakisBackbuffer> tPtr;
    typedef std::shared_ptr<const ArrakisBackbuffer> tConstPtr;

    uint32_t mImageIndex;

    VkSemaphore mAcquireSemaphore;
    VkSemaphore mRenderSemaphore;
	VkSemaphore mGuiRenderSemaphore;

    // signaled when this struct is ready for reuse
    VkFence mPresentFence;
};