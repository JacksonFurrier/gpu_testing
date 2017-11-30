#include "ArrakisRHIVulkan.h"
#include "ArrakisRHIVulkanPrivate.h"
#include "ArrakisDebugVulkan.h"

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
    //TODO: check if we are running now?
    //if yes suspend all threads!
    VkResult U_ASSERT_ONLY vResult;

    if(!mDevice)
    {
        if (!gIsRHIInitialized)
            assert(false);

        CreateInstance();
            
        uint32_t vGPUCount = 0;
        vResult = vkEnumeratePhysicalDevices(mInstance, &vGPUCount, nullptr);
        assert(vResult == VK_SUCCESS);

        std::vector<VkPhysicalDevice> vPhysicalDevices(vGPUCount);
        vResult = vkEnumeratePhysicalDevices(mInstance, &vGPUCount, vPhysicalDevices.data());
        assert(vResult == VK_SUCCESS);

#ifdef VULKAN_DEVICE_GROUP_ENABLED
        vGPUCount = 1;
        gHasMultiAdapter = true;

        mDevice = new ArrakisDeviceVulkan(gHasMultiAdapter);
        mDevice->CreateDeviceGroup();
#else
        uint32_t vIndex = 0;
        for(const auto& vPhysDevice : vPhysicalDevices)
        {
            ArrakisDeviceVulkan* vDevice = new ArrakisDeviceVulkan(vPhysDevice);
            vDevice->CreateDevice();
            mDevices.push_back(vDevice);
            vIndex++;
        }
    }
#endif
}

void ArrakisDynamicRHIVulkan::CreateInstance()
{
    VkResult U_ASSERT_ONLY vResult;

    VkApplicationInfo vApplicationInfo = {};
    vApplicationInfo.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
    vApplicationInfo.pNext = nullptr;
    vApplicationInfo.pApplicationName = "Arrakis";
    vApplicationInfo.applicationVersion = 0;
    vApplicationInfo.pEngineName = "Arrakis";
    vApplicationInfo.engineVersion = static_cast<uint32_t>(1.0f);

    VkInstanceCreateInfo vInstanceInfo = {};
    vInstanceInfo.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
    vInstanceInfo.pNext = nullptr;
    vInstanceInfo.flags = 0;
    vInstanceInfo.pApplicationInfo = &vApplicationInfo;

    std::vector<std::string> vInstanceExtensions;
    std::vector<std::string> vInstanceLayers;

    GetInstanceLayersAndExtensions(vInstanceExtensions, vInstanceLayers);

    vInstanceInfo.enabledExtensionCount = vInstanceExtensions.size(); //not good                
    vInstanceInfo.ppEnabledExtensionNames = vInstanceInfo.enabledExtensionCount > 0 ? (const char* const*)(vInstanceExtensions.data()) : nullptr; //TODO

    #if VULKAN_HAS_DEBUGGING_ENABLED
        vInstanceInfo.enabledLayerCount = static_cast<uint32_t>(vInstanceLayers.size());
        vInstanceInfo.ppEnabledLayerNames = vInstanceInfo.enabledLayerCount > 0 ? vInstanceLayers.data() : nullptr;
    #endif

    vResult = vkCreateInstance(&vInstanceInfo, nullptr, &mInstance);
    //TODO: add more information to this later
    assert(vResult == VK_SUCCESS);

    VkDebugReportFlagsEXT vDebugReportFlags = VK_DEBUG_REPORT_ERROR_BIT_EXT |
                                              VK_DEBUG_REPORT_WARNING_BIT_EXT |
                                              VK_DEBUG_REPORT_PERFORMANCE_WARNING_BIT_EXT;

    vkdebug::vkSetupDebugging(mInstance, vDebugReportFlags, VK_NULL_HANDLE); //TODO: later change naming
}

void ArrakisDynamicRHIVulkan::RHIShutdown()
{

}