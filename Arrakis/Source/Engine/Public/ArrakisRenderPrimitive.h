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

class ArrakisRenderPrimitive {
public:
    using tPtr = std::shared_ptr<ArrakisRenderPrimitive>;
    using tConstPtr = std::shared_ptr<const ArrakisRenderPrimitive>;

    virtual void Init() = 0;

private:

}

class ArrakisDefaultRenderer :
    public ArrakisRenderPrimitive {
public:

    void Init();

private:
    void InitDescriptorSets();
    void InitPipelines();
}