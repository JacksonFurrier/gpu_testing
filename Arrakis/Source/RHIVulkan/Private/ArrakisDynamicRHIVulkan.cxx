#include "ArrakisDynamicRHIVulkan.h"
#include "ArrakisRHIVulkan.h"
#include "ArrakisRHIVulkanPrivate.h"
#include "ArrakisDebugVulkan.h"

#include <cassert>


ArrakisDynamicRHIVulkan::ArrakisDynamicRHIVulkan()
{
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

// void ArrakisDynamicRHIVulkan::InitGPU(VkDevice aDevice)
// {    
// }

// void ArrakisDynamicRHIVulkan::InitDevice(VkDevice aDevice)
// {
// }

void ArrakisDynamicRHIVulkan::RHICreateSmaplerState()
{
}

void ArrakisDynamicRHIVulkan::RHICreateRasterizerState()
{
}

void ArrakisDynamicRHIVulkan::RHICreateBlendState()
{
}

void ArrakisDynamicRHIVulkan::RHIDepthStencilState()
{
}

void ArrakisDynamicRHIVulkan::RHICreateVertexShader()
{
}

void ArrakisDynamicRHIVulkan::RHICreateTessControlShader()
{
}

void ArrakisDynamicRHIVulkan::RHICreateTessEvalShader()
{
}

void ArrakisDynamicRHIVulkan::RHICreateGeometryShader()
{
}

void ArrakisDynamicRHIVulkan::RHICreatePixelShader()
{
}

void ArrakisDynamicRHIVulkan::RHICreateFragmentShader()
{
}

void ArrakisDynamicRHIVulkan::RHICreateComputeShader()
{
}

void ArrakisDynamicRHIVulkan::RHICreateComputeFence()
{
}

void ArrakisDynamicRHIVulkan::RHICreateGraphicsPipelineState()
{
}

void ArrakisDynamicRHIVulkan::RHICreateBuffer()
{
}

void ArrakisDynamicRHIVulkan::RHICreateIndexBuffer()
{
}

void ArrakisDynamicRHIVulkan::RHICreateVertexBuffer()
{
}

void ArrakisDynamicRHIVulkan::RHICreateSampler()
{
}

void ArrakisDynamicRHIVulkan::RHICreateTexture()
{
}

void ArrakisDynamicRHIVulkan::RHICreateTexture3D()
{
}

void ArrakisDynamicRHIVulkan::RHICreateTexture2D()
{
}

void ArrakisDynamicRHIVulkan::RHICreateTexture2DArray()
{
}

void ArrakisDynamicRHIVulkan::RHICreateShaderResourceView()
{
}

void ArrakisDynamicRHIVulkan::RHIUpdateTexture2D()
{
}

void ArrakisDynamicRHIVulkan::RHIUpdateTexture3D()
{
}

void ArrakisDynamicRHIVulkan::RHICreateViewport()
{
}

void ArrakisDynamicRHIVulkan::RHIResizeViewport()
{
}

void ArrakisDynamicRHIVulkan::RHISuspendRendering()
{
}

void ArrakisDynamicRHIVulkan::RHIResumeRendering()
{
}

bool ArrakisDynamicRHIVulkan::RHIIsRenderingSuspended()
{
    return false;
}

void ArrakisDynamicRHIVulkan::RHIGetSupportResolution()
{
}

void ArrakisDynamicRHIVulkan::RHIExecuteCommandList()
{
}

ArrakisComputeContext* ArrakisDynamicRHIVulkan::RHIGetDefaultComputeContext()
{
    return nullptr;
}

ArrakisRenderContext* ArrakisDynamicRHIVulkan::RHIGetDefaultContext()
{
    return nullptr;
}
