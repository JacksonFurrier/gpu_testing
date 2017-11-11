#pragma once 

#if defined(NDEBUG) && defined(__GNUC__) //change to custom debug macro later ;)
    #define VULKAN_HAS_DEBUGGING_ENABLED 1
    #define VULKAN_DISABLE_DEBUG_CALLBACK 1
#else
    #define VULKAN_HAS_DEBUGGING_ENABLED 0
#endif

#if defined(VULKAN_OPTIMIZATION)
    

#endif

//some more global Vulkan API settings