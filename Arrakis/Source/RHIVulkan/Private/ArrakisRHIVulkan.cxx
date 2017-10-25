#include "ArrakisRHIVulkan.h"
#include "ArrakisDynamicRHIVulkan.h"

#ifdef _WIN32 // _WIN32
    //#include <minwindef.h>
    //#include <Winbase.h>    
    #include <windows.h>
    static HMODULE gVulkanDLLModule = nullptr;
#else // _WIN32
    //TODO: support Linux, OSX
#endif // _WIN32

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

void ArrakisDynamicRHIVulkan::RHIInit()
{
    if (!LoadVulkanDynamicLibrary())
    {
        //TODO: Handle errors and log warnings etc.. not needed for proto
        return;
    }
    InitInstance();
}


void ArrakisDynamicRHIVulkan::RHIShutdown()
{

}