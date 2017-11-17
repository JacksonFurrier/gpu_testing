#include "ArrakisRHIVulkan.h"
#include <cassert>

#ifdef _WIN32 // _WIN32 ugly but works for now
    //add optimization for this part to slice header functionality
    #include <windows.h>
    static HMODULE gVulkanDLLModule = nullptr;

    static bool LoadVulkanDynamicLibrary()
    {    
        gVulkanDLLModule = ::LoadLibraryW(L"vulkan-1.dll"); //TODO: we need to have a TEXT macro or STR macro or smt
        return gVulkanDLLModule != nullptr;
    }
    
    static void FreeVulkanDynamicLibrary()
    {
        if(gVulkanDLLModule != nullptr)
        {
            ::FreeLibrary(gVulkanDLLModule);
            gVulkanDLLModule = nullptr;
        }
    }

#else // _WIN32
    //TODO: support Linux, OSX
#endif // _WIN32

void ArrakisDynamicRHIVulkan::RHIInit()
{
    if (!LoadVulkanDynamicLibrary())
    {
        //TODO: Handle errors and log warnings etc... not needed for proto
        return;
    }
    if( !gIsRHIInitialized )
    {
        InitInstance();
    }
        
}

void ArrakisDynamicRHIVulkan::InitInstance()
{
    VkResult vResult;

    VkApplicationInfo vApplicationInfo = {};
    vApplicationInfo.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
    vApplicationInfo.pNext = NULL;
    vApplicationInfo.pApplicationName = mApplicationName.c_str();
    vApplicationInfo.applicationVersion = 1;
    vApplicationInfo.pEngineName = mApplicationName.c_str();
    vApplicationInfo.engineVersion = 1;
    vApplicationInfo.apiVersion = VK_HEADER_VERSION;

    VkInstanceCreateInfo vInstanceInfo = {};
    vInstanceInfo.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
    vInstanceInfo.pNext = NULL;
    vInstanceInfo.flags = 0;
    vInstanceInfo.pApplicationInfo = &vApplicationInfo;

    std::vector<std::string> vInstanceExtensions;
    std::vector<std::string> vInstanceLayers;

    GetInstanceLayersAndExtensions(vInstanceExtensions, vInstanceLayers);

    vInstanceInfo.enabledLayerCount = vInstanceLayers.size();
    vInstanceInfo.ppEnabledLayerNames = !vInstanceLayers.empty() ? reinterpret_cast<const char* const*>(vInstanceLayers.data()) : nullptr;

    vInstanceInfo.enabledExtensionCount = vInstanceExtensions.size();
    vInstanceInfo.ppEnabledExtensionNames = !vInstanceExtensions.empty() ? reinterpret_cast<const char* const*>(vInstanceExtensions.data()) : nullptr;
    
    mInstance = VK_NULL_HANDLE;
    vResult = vkCreateInstance(&vInstanceInfo, NULL, &mInstance);
    assert(vResult == VK_SUCCESS);

    VkDebugReportFlagsEXT vDebugReportFlags = VK_DEBUG_REPORT_ERROR_BIT_EXT |
                                              VK_DEBUG_REPORT_WARNING_BIT_EXT |
                                              VK_DEBUG_REPORT_PERFORMANCE_WARNING_BIT_EXT;

    vkdebug::vkSetupDebugging(mInstance, vDebugReportFlags, VK_NULL_HANDLE);

}


void ArrakisDynamicRHIVulkan::RHIShutdown()
{

}