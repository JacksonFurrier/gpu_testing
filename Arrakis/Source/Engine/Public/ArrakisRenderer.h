#pragma once

#define GLM_FORCE_RADIANS
#define GLM_FORCE_DEPTH_ZERO_TO_ONE
#include "glm/glm.hpp"
#include <glm/gtc/matrix_transform.hpp>

#if defined(NDEBUG) && defined(__GNUC__)
#define U_ASSERT_ONLY __attribute__((unused))
#else
#define U_ASSERT_ONLY
#endif

#define VK_USE_PLATFORM_WIN32_KHR

#include "ArrakisRenderInfo.h"
#include "ArrakisRenderContextVulkan.h"
#include "ArrakisRenderPrimitive.h"

#include <vector>

class ArrakisRenderer
{
    using tPtr = std::shared_ptr<ArrakisRenderer>;
    using tConstPtr = std::shared_ptr<const ArrakisRenderer>;

    const uint32_t mThreadCount;
    const ArrakisRenderInfo::tPtr mInfoPtr;
    const uint32_t mFramebufferCount;
    const ArrakisRenderContextVulkan::tPtr mRenderContext;

    std::vector<ArrakisRenderPrimitive::tPtr> mPrimitives;
public:

    ArrakisRenderer(const uint32_t aThreadCount, ArrakisRenderInfo::tPtr& aInfoPtr,
                    const uint32_t aFramebufferCount, ArrakisRenderContextVulkan::tPtr aRenderContext);

    void Init();
    void Render();

private:
    void InitRenderPass();


    VkRenderPass mRenderPass;

};