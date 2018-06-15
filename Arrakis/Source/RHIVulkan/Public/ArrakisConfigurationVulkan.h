#pragma once 

#if defined(NDEBUG) && defined(__GNUC__) //change to custom debug macro later ;)
    #define VULKAN_HAS_DEBUGGING_ENABLED 1
    #define VULKAN_DISABLE_DEBUG_CALLBACK 1
    #define VULKAN_HAS_DRAW_MARKERS_ENABLED 1
#else
    #define VULKAN_HAS_DEBUGGING_ENABLED 1
#endif

#if defined(VULKAN_EXTENSION_OPTIMIZATION)
    #define VULKAN_HALF_FLOAT_STORE 1
#endif

#if defined(VULKAN_EXPERIMENTAL_FEATURES_ENABLE)
    #define VULKAN_DEVICE_GROUP_ENABLED 1    
    //few more to come
#endif

#define VULKAN_DYNAMICALLYLOADED 1
//some more global Vulkan API settings