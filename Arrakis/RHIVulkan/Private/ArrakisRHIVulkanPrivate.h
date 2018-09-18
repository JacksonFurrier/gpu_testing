#pragma once
//add all

#include "RHI/Public/ArrakisRHI.h"

#ifdef _WIN32
#    define VK_USE_PLATFORM_WIN32_KHR 1
//allow platform types...
#else
//Support Nix and mOS
#endif

#ifdef VULKAN_DYNAMICALLYLOADED
#    include "ArrakisLoaderVulkan.h"
#else
#    include "vulkan/vulkan_h_wrapper.h"
#endif

#if defined(NDEBUG) && defined(__GNUC__)
#    define U_ASSERT_ONLY __attribute__((unused))
#else
#    define U_ASSERT_ONLY
#endif