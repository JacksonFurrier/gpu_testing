#pragma once
//add all 

#include "ArrakisRHI.h"

#if _WIN32
    #define VK_USE_PLATFORM_WIN32_KHR 1
    //allow platform types...
#else
    //Support Nix and mOS
#endif

#if VULKAN_DYNAMICALLYLOADED
    #include "ArrakisVulkanLoader.h"
#else
    #include <vulkan/vulkan.h>
#endif

#if defined(NDEBUG) && defined(__GNUC__)
    #define U_ASSERT_ONLY __attribute__((unused))
#else
    #define U_ASSERT_ONLY
#endif