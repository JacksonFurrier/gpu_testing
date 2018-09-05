#include "RHIVulkan/Public/ArrakisRHIVulkan.h"

#include "RHIVulkan/Private/ArrakisRHIVulkanPrivate.h"
#include "RHIVulkan/Public/ArrakisConfigurationVulkan.h"
#include "RHIVulkan/Public/ArrakisDebugVulkan.h"
#include "RHIVulkan/Public/ArrakisWindowVulkan.h"

#ifdef ARRAKIS_WINDOWS  // _WIN32 ugly but works for now
//add optimization for this part to slice header functionality
#    include "Common/windows_h_wrapper.h"
static HMODULE gVulkanDLLModule = nullptr;

static bool LoadVulkanDynamicLibrary() {
    gVulkanDLLModule =
      ::LoadLibraryW(L"vulkan-1.dll");  //TODO: we need to have a TEXT macro or STR macro or smt
    return gVulkanDLLModule != nullptr;
}

static void FreeVulkanDynamicLibrary() {
    if (gVulkanDLLModule != nullptr) {
        ::FreeLibrary(gVulkanDLLModule);
        gVulkanDLLModule = nullptr;
    }
}

static void LoadBaseVulkanFunctions() {
    vkEnumerateInstanceExtensionProperties =
      reinterpret_cast<PFN_vkEnumerateInstanceExtensionProperties>(
        GetProcAddress(gVulkanDLLModule, "vkEnumerateInstanceExtensionProperties"));
    vkEnumerateInstanceLayerProperties = reinterpret_cast<PFN_vkEnumerateInstanceLayerProperties>(
      GetProcAddress(gVulkanDLLModule, "vkEnumerateInstanceLayerProperties"));
    vkCreateInstance =
      reinterpret_cast<PFN_vkCreateInstance>(GetProcAddress(gVulkanDLLModule, "vkCreateInstance"));
    vkGetInstanceProcAddr = reinterpret_cast<PFN_vkGetInstanceProcAddr>(
      GetProcAddress(gVulkanDLLModule, "vkGetInstanceProcAddr"));
    vkGetDeviceProcAddr = reinterpret_cast<PFN_vkGetDeviceProcAddr>(
      GetProcAddress(gVulkanDLLModule, "vkGetDeviceProcAddr"));
}

#else  // _WIN32
#    error "Unsupported platform"//TODO: support Linux, OSX
#endif  // _WIN32

void ArrakisDynamicRHIVulkan::RHIInit(ArrakisWindow* aWindow) {
    if (!LoadVulkanDynamicLibrary()) {
        //TODO: Handle errors and log warnings etc... not needed for proto
        return;
    }
    if (!gIsRHIInitialized) {
        LoadBaseVulkanFunctions();
        InitInstance(aWindow);
    }
}

void ArrakisDynamicRHIVulkan::InitInstance(ArrakisWindow* aWindow) {
    //TODO: check if we are running now?
    //if yes suspend all threads!
    VkResult U_ASSERT_ONLY vResult;

    if (!mDevice) {
        if (gIsRHIInitialized)
            assert(false);

        CreateInstance(aWindow);

        uint32_t vGPUCount = 0;
        vResult =
          vkEnumeratePhysicalDevices(reinterpret_cast<VkInstance>(mInstance), &vGPUCount, nullptr);
        assert(vResult == VK_SUCCESS);

        std::vector<VkPhysicalDevice> vPhysicalDevices(vGPUCount);
        vResult = vkEnumeratePhysicalDevices(reinterpret_cast<VkInstance>(mInstance), &vGPUCount,
                                             vPhysicalDevices.data());
        assert(vResult == VK_SUCCESS);

#ifdef VULKAN_DEVICE_GROUP_ENABLED
        vGPUCount = 1;
        gHasMultiAdapter = true;

        mDevice = new ArrakisDeviceVulkan(gHasMultiAdapter);
        mDevice->CreateDeviceGroup(reinterpret_cast<VkInstance>(mInstance));
#else
        uint32_t vIndex = 0;
        for (const auto& vPhysDevice : vPhysicalDevices) {
            ArrakisDeviceVulkan* vDevice = new ArrakisDeviceVulkan(vPhysDevice);
            vDevice->CreateDevice();
            mDevices.push_back(vDevice);
            vIndex++;
        }
        if (mDevice == nullptr && mDevices.size() > 0) {
            mDevice = mDevices[0];
        }

#endif
    }
}

void ArrakisDynamicRHIVulkan::CreateInstance(ArrakisWindow* aWindow) {
    VkResult U_ASSERT_ONLY vResult;

    VkApplicationInfo vApplicationInfo = {};
    vApplicationInfo.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
    vApplicationInfo.pNext = nullptr;
    vApplicationInfo.pApplicationName = "Arrakis";
    vApplicationInfo.applicationVersion = 0;
    vApplicationInfo.pEngineName = "Arrakis";
    vApplicationInfo.engineVersion = static_cast<uint32_t>(1.0f);
    vApplicationInfo.apiVersion = VK_API_VERSION_1_1;

    VkInstanceCreateInfo vInstanceInfo = {};
    vInstanceInfo.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
    vInstanceInfo.pNext = nullptr;
    vInstanceInfo.flags = 0;
    vInstanceInfo.pApplicationInfo = &vApplicationInfo;

    std::vector<const char*> vInstanceExtensions;
    std::vector<const char*> vInstanceLayers;

    GetInstanceLayersAndExtensions(vInstanceExtensions, vInstanceLayers);
    for (uint32_t i = 0; i < aWindow->GetRequiredExtensionCount(); ++i) {
        vInstanceExtensions.push_back(aWindow->GetRequiredExtensions()[i]);
    }

    vInstanceInfo.enabledExtensionCount =
      static_cast<uint32_t>(vInstanceExtensions.size());  //not good
    vInstanceInfo.ppEnabledExtensionNames =
      vInstanceInfo.enabledExtensionCount > 0 ? vInstanceExtensions.data() : nullptr;

#ifdef VULKAN_HAS_DEBUGGING_ENABLED
    vInstanceInfo.enabledLayerCount = static_cast<uint32_t>(vInstanceLayers.size());
    vInstanceInfo.ppEnabledLayerNames =
      vInstanceInfo.enabledLayerCount > 0 ? vInstanceLayers.data() : nullptr;
#endif

    vResult = vkCreateInstance(&vInstanceInfo, nullptr, reinterpret_cast<VkInstance*>(&mInstance));
    assert(vResult == VK_SUCCESS);

    VkDebugReportFlagsEXT vDebugReportFlags = VK_DEBUG_REPORT_ERROR_BIT_EXT
                                              | VK_DEBUG_REPORT_WARNING_BIT_EXT
                                              | VK_DEBUG_REPORT_PERFORMANCE_WARNING_BIT_EXT;

    vkdebug::vkSetupDebugging(reinterpret_cast<VkInstance>(mInstance), vDebugReportFlags,
                              VK_NULL_HANDLE);  //TODO: later change naming

    LoadVulkanFunctions(reinterpret_cast<VkInstance>(mInstance));
    ArrakisWindowVulkan* vWindow = static_cast<ArrakisWindowVulkan*>(aWindow);
    vWindow->CreateSurface(reinterpret_cast<VkInstance>(mInstance));
}

void ArrakisDynamicRHIVulkan::LoadVulkanFunctions(void* _aInstance) const {
    const auto aInstance = reinterpret_cast<VkInstance>(_aInstance);
#ifdef ARRAKIS_WINDOWS
    vkEnumeratePhysicalDevices = reinterpret_cast<PFN_vkEnumeratePhysicalDevices>(
      vkGetInstanceProcAddr(aInstance, "vkEnumeratePhysicalDevices"));
    vkEnumeratePhysicalDeviceGroups = reinterpret_cast<PFN_vkEnumeratePhysicalDeviceGroups>(
      vkGetInstanceProcAddr(aInstance, "vkEnumeratePhysicalDeviceGroups"));
    vkGetPhysicalDeviceProperties = reinterpret_cast<PFN_vkGetPhysicalDeviceProperties>(
      vkGetInstanceProcAddr(aInstance, "vkGetPhysicalDeviceProperties"));
    vkEnumerateDeviceLayerProperties = reinterpret_cast<PFN_vkEnumerateDeviceLayerProperties>(
      vkGetInstanceProcAddr(aInstance, "vkEnumerateDeviceLayerProperties"));
    vkEnumerateDeviceExtensionProperties =
      reinterpret_cast<PFN_vkEnumerateDeviceExtensionProperties>(
        vkGetInstanceProcAddr(aInstance, "vkEnumerateDeviceExtensionProperties"));
    vkGetPhysicalDeviceQueueFamilyProperties =
      reinterpret_cast<PFN_vkGetPhysicalDeviceQueueFamilyProperties>(
        vkGetInstanceProcAddr(aInstance, "vkGetPhysicalDeviceQueueFamilyProperties"));
    vkGetPhysicalDeviceFeatures = reinterpret_cast<PFN_vkGetPhysicalDeviceFeatures>(
      vkGetInstanceProcAddr(aInstance, "vkGetPhysicalDeviceFeatures"));
    vkCreateDevice =
      reinterpret_cast<PFN_vkCreateDevice>(vkGetInstanceProcAddr(aInstance, "vkCreateDevice"));
    vkGetPhysicalDeviceFormatProperties = reinterpret_cast<PFN_vkGetPhysicalDeviceFormatProperties>(
      vkGetInstanceProcAddr(aInstance, "vkGetPhysicalDeviceFormatProperties"));
    vkGetPhysicalDeviceMemoryProperties = reinterpret_cast<PFN_vkGetPhysicalDeviceMemoryProperties>(
      vkGetInstanceProcAddr(aInstance, "vkGetPhysicalDeviceMemoryProperties"));

    vkCmdPipelineBarrier = reinterpret_cast<PFN_vkCmdPipelineBarrier>(
      vkGetInstanceProcAddr(aInstance, "vkCmdPipelineBarrier"));
    vkCreateShaderModule = reinterpret_cast<PFN_vkCreateShaderModule>(
      vkGetInstanceProcAddr(aInstance, "vkCreateShaderModule"));

    vkCreateBuffer =
      reinterpret_cast<PFN_vkCreateBuffer>(vkGetInstanceProcAddr(aInstance, "vkCreateBuffer"));
    vkGetBufferMemoryRequirements = reinterpret_cast<PFN_vkGetBufferMemoryRequirements>(
      vkGetInstanceProcAddr(aInstance, "vkGetBufferMemoryRequirements"));
    vkMapMemory =
      reinterpret_cast<PFN_vkMapMemory>(vkGetInstanceProcAddr(aInstance, "vkMapMemory"));
    vkUnmapMemory =
      reinterpret_cast<PFN_vkUnmapMemory>(vkGetInstanceProcAddr(aInstance, "vkUnmapMemory"));
    vkFlushMappedMemoryRanges = reinterpret_cast<PFN_vkFlushMappedMemoryRanges>(
      vkGetInstanceProcAddr(aInstance, "vkFlushMappedMemoryRanges"));
    vkInvalidateMappedMemoryRanges = reinterpret_cast<PFN_vkInvalidateMappedMemoryRanges>(
      vkGetInstanceProcAddr(aInstance, "vkInvalidateMappedMemoryRanges"));
    vkBindBufferMemory = reinterpret_cast<PFN_vkBindBufferMemory>(
      vkGetInstanceProcAddr(aInstance, "vkBindBufferMemory"));
    vkDestroyBuffer =
      reinterpret_cast<PFN_vkDestroyBuffer>(vkGetInstanceProcAddr(aInstance, "vkDestroyBuffer"));

    vkAllocateMemory =
      reinterpret_cast<PFN_vkAllocateMemory>(vkGetInstanceProcAddr(aInstance, "vkAllocateMemory"));
    vkFreeMemory =
      reinterpret_cast<PFN_vkFreeMemory>(vkGetInstanceProcAddr(aInstance, "vkFreeMemory"));
    vkCreateRenderPass = reinterpret_cast<PFN_vkCreateRenderPass>(
      vkGetInstanceProcAddr(aInstance, "vkCreateRenderPass"));
    vkCmdBeginRenderPass = reinterpret_cast<PFN_vkCmdBeginRenderPass>(
      vkGetInstanceProcAddr(aInstance, "vkCmdBeginRenderPass"));
    vkCmdEndRenderPass = reinterpret_cast<PFN_vkCmdEndRenderPass>(
      vkGetInstanceProcAddr(aInstance, "vkCmdEndRenderPass"));
    vkCmdNextSubpass =
      reinterpret_cast<PFN_vkCmdNextSubpass>(vkGetInstanceProcAddr(aInstance, "vkCmdNextSubpass"));
    vkCmdExecuteCommands = reinterpret_cast<PFN_vkCmdExecuteCommands>(
      vkGetInstanceProcAddr(aInstance, "vkCmdExecuteCommands"));

    vkCreateImage =
      reinterpret_cast<PFN_vkCreateImage>(vkGetInstanceProcAddr(aInstance, "vkCreateImage"));
    vkGetImageMemoryRequirements = reinterpret_cast<PFN_vkGetImageMemoryRequirements>(
      vkGetInstanceProcAddr(aInstance, "vkGetImageMemoryRequirements"));
    vkCreateImageView = reinterpret_cast<PFN_vkCreateImageView>(
      vkGetInstanceProcAddr(aInstance, "vkCreateImageView"));
    vkDestroyImageView = reinterpret_cast<PFN_vkDestroyImageView>(
      vkGetInstanceProcAddr(aInstance, "vkDestroyImageView"));
    vkBindImageMemory = reinterpret_cast<PFN_vkBindImageMemory>(
      vkGetInstanceProcAddr(aInstance, "vkBindImageMemory"));
    vkGetImageSubresourceLayout = reinterpret_cast<PFN_vkGetImageSubresourceLayout>(
      vkGetInstanceProcAddr(aInstance, "vkGetImageSubresourceLayout"));
    vkCmdCopyImage =
      reinterpret_cast<PFN_vkCmdCopyImage>(vkGetInstanceProcAddr(aInstance, "vkCmdCopyImage"));
    vkCmdBlitImage =
      reinterpret_cast<PFN_vkCmdBlitImage>(vkGetInstanceProcAddr(aInstance, "vkCmdBlitImage"));
    vkDestroyImage =
      reinterpret_cast<PFN_vkDestroyImage>(vkGetInstanceProcAddr(aInstance, "vkDestroyImage"));

    vkCmdClearAttachments = reinterpret_cast<PFN_vkCmdClearAttachments>(
      vkGetInstanceProcAddr(aInstance, "vkCmdClearAttachments"));

    vkCmdCopyBuffer =
      reinterpret_cast<PFN_vkCmdCopyBuffer>(vkGetInstanceProcAddr(aInstance, "vkCmdCopyBuffer"));
    vkCmdCopyBufferToImage = reinterpret_cast<PFN_vkCmdCopyBufferToImage>(
      vkGetInstanceProcAddr(aInstance, "vkCmdCopyBufferToImage"));

    vkCreateSampler =
      reinterpret_cast<PFN_vkCreateSampler>(vkGetInstanceProcAddr(aInstance, "vkCreateSampler"));
    vkDestroySampler =
      reinterpret_cast<PFN_vkDestroySampler>(vkGetInstanceProcAddr(aInstance, "vkDestroySampler"));
    ;

    vkCreateSemaphore = reinterpret_cast<PFN_vkCreateSemaphore>(
      vkGetInstanceProcAddr(aInstance, "vkCreateSemaphore"));
    vkDestroySemaphore = reinterpret_cast<PFN_vkDestroySemaphore>(
      vkGetInstanceProcAddr(aInstance, "vkDestroySemaphore"));

    vkCreateFence =
      reinterpret_cast<PFN_vkCreateFence>(vkGetInstanceProcAddr(aInstance, "vkCreateFence"));
    vkDestroyFence =
      reinterpret_cast<PFN_vkDestroyFence>(vkGetInstanceProcAddr(aInstance, "vkDestroyFence"));
    vkWaitForFences =
      reinterpret_cast<PFN_vkWaitForFences>(vkGetInstanceProcAddr(aInstance, "vkWaitForFences"));
    vkResetFences =
      reinterpret_cast<PFN_vkResetFences>(vkGetInstanceProcAddr(aInstance, "vkResetFences"));
    ;

    vkCreateCommandPool = reinterpret_cast<PFN_vkCreateCommandPool>(
      vkGetInstanceProcAddr(aInstance, "vkCreateCommandPool"));
    vkDestroyCommandPool = reinterpret_cast<PFN_vkDestroyCommandPool>(
      vkGetInstanceProcAddr(aInstance, "vkDestroyCommandPool"));
    ;

    vkAllocateCommandBuffers = reinterpret_cast<PFN_vkAllocateCommandBuffers>(
      vkGetInstanceProcAddr(aInstance, "vkAllocateCommandBuffers"));
    vkBeginCommandBuffer = reinterpret_cast<PFN_vkBeginCommandBuffer>(
      vkGetInstanceProcAddr(aInstance, "vkBeginCommandBuffer"));
    vkEndCommandBuffer = reinterpret_cast<PFN_vkEndCommandBuffer>(
      vkGetInstanceProcAddr(aInstance, "vkEndCommandBuffer"));

    vkGetDeviceQueue =
      reinterpret_cast<PFN_vkGetDeviceQueue>(vkGetInstanceProcAddr(aInstance, "vkGetDeviceQueue"));
    vkQueueSubmit =
      reinterpret_cast<PFN_vkQueueSubmit>(vkGetInstanceProcAddr(aInstance, "vkQueueSubmit"));
    vkQueueWaitIdle =
      reinterpret_cast<PFN_vkQueueWaitIdle>(vkGetInstanceProcAddr(aInstance, "vkQueueWaitIdle"));

    vkDeviceWaitIdle =
      reinterpret_cast<PFN_vkDeviceWaitIdle>(vkGetInstanceProcAddr(aInstance, "vkDeviceWaitIdle"));

    vkCreateFramebuffer = reinterpret_cast<PFN_vkCreateFramebuffer>(
      vkGetInstanceProcAddr(aInstance, "vkCreateFramebuffer"));

    vkCreatePipelineCache = reinterpret_cast<PFN_vkCreatePipelineCache>(
      vkGetInstanceProcAddr(aInstance, "vkCreatePipelineCache"));
    vkCreatePipelineLayout = reinterpret_cast<PFN_vkCreatePipelineLayout>(
      vkGetInstanceProcAddr(aInstance, "vkCreatePipelineLayout"));
    vkCreateGraphicsPipelines = reinterpret_cast<PFN_vkCreateGraphicsPipelines>(
      vkGetInstanceProcAddr(aInstance, "vkCreateGraphicsPipelines"));
    vkCreateComputePipelines = reinterpret_cast<PFN_vkCreateComputePipelines>(
      vkGetInstanceProcAddr(aInstance, "vkCreateComputePipelines"));

    vkCreateDescriptorPool = reinterpret_cast<PFN_vkCreateDescriptorPool>(
      vkGetInstanceProcAddr(aInstance, "vkCreateDescriptorPool"));
    vkCreateDescriptorSetLayout = reinterpret_cast<PFN_vkCreateDescriptorSetLayout>(
      vkGetInstanceProcAddr(aInstance, "vkCreateDescriptorSetLayout"));

    vkAllocateDescriptorSets = reinterpret_cast<PFN_vkAllocateDescriptorSets>(
      vkGetInstanceProcAddr(aInstance, "vkAllocateDescriptorSets"));
    vkUpdateDescriptorSets = reinterpret_cast<PFN_vkUpdateDescriptorSets>(
      vkGetInstanceProcAddr(aInstance, "vkUpdateDescriptorSets"));

    vkCmdBindDescriptorSets = reinterpret_cast<PFN_vkCmdBindDescriptorSets>(
      vkGetInstanceProcAddr(aInstance, "vkCmdBindDescriptorSets"));
    vkCmdBindPipeline = reinterpret_cast<PFN_vkCmdBindPipeline>(
      vkGetInstanceProcAddr(aInstance, "vkCmdBindPipeline"));
    vkCmdBindVertexBuffers = reinterpret_cast<PFN_vkCmdBindVertexBuffers>(
      vkGetInstanceProcAddr(aInstance, "vkCmdBindVertexBuffers"));
    vkCmdBindIndexBuffer = reinterpret_cast<PFN_vkCmdBindIndexBuffer>(
      vkGetInstanceProcAddr(aInstance, "vkCmdBindIndexBuffer"));

    vkCmdSetViewport =
      reinterpret_cast<PFN_vkCmdSetViewport>(vkGetInstanceProcAddr(aInstance, "vkCmdSetViewport"));
    vkCmdSetScissor =
      reinterpret_cast<PFN_vkCmdSetScissor>(vkGetInstanceProcAddr(aInstance, "vkCmdSetScissor"));
    vkCmdSetLineWidth = reinterpret_cast<PFN_vkCmdSetLineWidth>(
      vkGetInstanceProcAddr(aInstance, "vkCmdSetLineWidth"));
    vkCmdSetDepthBias = reinterpret_cast<PFN_vkCmdSetDepthBias>(
      vkGetInstanceProcAddr(aInstance, "vkCmdSetDepthBias"));
    vkCmdPushConstants = reinterpret_cast<PFN_vkCmdPushConstants>(
      vkGetInstanceProcAddr(aInstance, "vkCmdPushConstants"));
    ;

    vkCmdDrawIndexed =
      reinterpret_cast<PFN_vkCmdDrawIndexed>(vkGetInstanceProcAddr(aInstance, "vkCmdDrawIndexed"));
    vkCmdDraw = reinterpret_cast<PFN_vkCmdDraw>(vkGetInstanceProcAddr(aInstance, "vkCmdDraw"));
    vkCmdDrawIndexedIndirect = reinterpret_cast<PFN_vkCmdDrawIndexedIndirect>(
      vkGetInstanceProcAddr(aInstance, "vkCmdDrawIndexedIndirect"));
    vkCmdDrawIndirect = reinterpret_cast<PFN_vkCmdDrawIndirect>(
      vkGetInstanceProcAddr(aInstance, "vkCmdDrawIndirect"));
    vkCmdDispatch =
      reinterpret_cast<PFN_vkCmdDispatch>(vkGetInstanceProcAddr(aInstance, "vkCmdDispatch"));

    vkDestroyPipeline = reinterpret_cast<PFN_vkDestroyPipeline>(
      vkGetInstanceProcAddr(aInstance, "vkDestroyPipeline"));
    vkDestroyPipelineLayout = reinterpret_cast<PFN_vkDestroyPipelineLayout>(
      vkGetInstanceProcAddr(aInstance, "vkDestroyPipelineLayout"));
    ;
    vkDestroyDescriptorSetLayout = reinterpret_cast<PFN_vkDestroyDescriptorSetLayout>(
      vkGetInstanceProcAddr(aInstance, "vkDestroyDescriptorSetLayout"));
    vkDestroyDevice =
      reinterpret_cast<PFN_vkDestroyDevice>(vkGetInstanceProcAddr(aInstance, "vkDestroyDevice"));
    vkDestroyInstance = reinterpret_cast<PFN_vkDestroyInstance>(
      vkGetInstanceProcAddr(aInstance, "vkDestroyInstance"));
    vkDestroyDescriptorPool = reinterpret_cast<PFN_vkDestroyDescriptorPool>(
      vkGetInstanceProcAddr(aInstance, "vkDestroyDescriptorPool"));
    vkFreeCommandBuffers = reinterpret_cast<PFN_vkFreeCommandBuffers>(
      vkGetInstanceProcAddr(aInstance, "vkFreeCommandBuffers"));
    vkDestroyRenderPass = reinterpret_cast<PFN_vkDestroyRenderPass>(
      vkGetInstanceProcAddr(aInstance, "vkDestroyRenderPass"));
    vkDestroyFramebuffer = reinterpret_cast<PFN_vkDestroyFramebuffer>(
      vkGetInstanceProcAddr(aInstance, "vkDestroyFramebuffer"));
    vkDestroyShaderModule = reinterpret_cast<PFN_vkDestroyShaderModule>(
      vkGetInstanceProcAddr(aInstance, "vkDestroyShaderModule"));
    vkDestroyPipelineCache = reinterpret_cast<PFN_vkDestroyPipelineCache>(
      vkGetInstanceProcAddr(aInstance, "vkDestroyPipelineCache"));

    vkCreateQueryPool = reinterpret_cast<PFN_vkCreateQueryPool>(
      vkGetInstanceProcAddr(aInstance, "vkCreateQueryPool"));
    vkDestroyQueryPool = reinterpret_cast<PFN_vkDestroyQueryPool>(
      vkGetInstanceProcAddr(aInstance, "vkDestroyQueryPool"));
    vkGetQueryPoolResults = reinterpret_cast<PFN_vkGetQueryPoolResults>(
      vkGetInstanceProcAddr(aInstance, "vkGetQueryPoolResults"));

    vkCmdBeginQuery =
      reinterpret_cast<PFN_vkCmdBeginQuery>(vkGetInstanceProcAddr(aInstance, "vkCmdBeginQuery"));
    vkCmdEndQuery =
      reinterpret_cast<PFN_vkCmdEndQuery>(vkGetInstanceProcAddr(aInstance, "vkCmdEndQuery"));
    vkCmdResetQueryPool = reinterpret_cast<PFN_vkCmdResetQueryPool>(
      vkGetInstanceProcAddr(aInstance, "vkCmdResetQueryPool"));
    vkCmdCopyQueryPoolResults = reinterpret_cast<PFN_vkCmdCopyQueryPoolResults>(
      vkGetInstanceProcAddr(aInstance, "vkCmdCopyQueryPoolResults"));
    vkAcquireNextImageKHR = reinterpret_cast<PFN_vkAcquireNextImageKHR>(
      vkGetInstanceProcAddr(aInstance, "vkAcquireNextImageKHR"));
    vkDestroySurfaceKHR = reinterpret_cast<PFN_vkDestroySurfaceKHR>(
      vkGetInstanceProcAddr(aInstance, "vkDestroySurfaceKHR"));

    vkGetPhysicalDeviceSurfaceCapabilitiesKHR =
      reinterpret_cast<PFN_vkGetPhysicalDeviceSurfaceCapabilitiesKHR>(
        vkGetInstanceProcAddr(aInstance, "vkGetPhysicalDeviceSurfaceCapabilitiesKHR"));
    vkGetPhysicalDeviceSurfaceFormatsKHR =
      reinterpret_cast<PFN_vkGetPhysicalDeviceSurfaceFormatsKHR>(
        vkGetInstanceProcAddr(aInstance, "vkGetPhysicalDeviceSurfaceFormatsKHR"));
    vkGetPhysicalDeviceSurfacePresentModesKHR =
      reinterpret_cast<PFN_vkGetPhysicalDeviceSurfacePresentModesKHR>(
        vkGetInstanceProcAddr(aInstance, "vkGetPhysicalDeviceSurfacePresentModesKHR"));
    vkCreateSwapchainKHR = reinterpret_cast<PFN_vkCreateSwapchainKHR>(
      vkGetInstanceProcAddr(aInstance, "vkCreateSwapchainKHR"));
    vkGetPhysicalDeviceSurfaceSupportKHR =
      reinterpret_cast<PFN_vkGetPhysicalDeviceSurfaceSupportKHR>(
        vkGetInstanceProcAddr(aInstance, "vkGetPhysicalDeviceSurfaceSupportKHR"));
    vkGetSwapchainImagesKHR = reinterpret_cast<PFN_vkGetSwapchainImagesKHR>(
      vkGetInstanceProcAddr(aInstance, "vkGetSwapchainImagesKHR"));

    vkQueuePresentKHR = reinterpret_cast<PFN_vkQueuePresentKHR>(
      vkGetInstanceProcAddr(aInstance, "vkQueuePresentKHR"));

#else
#    error "Unsuported platform"
#endif
}

void ArrakisDynamicRHIVulkan::RHIShutdown() {
}

ArrakisDynamicRHIVulkan::~ArrakisDynamicRHIVulkan() {
    FreeVulkanDynamicLibrary();
}

ArrakisDynamicRHI* CreateRHI() {
    return new ArrakisDynamicRHIVulkan;
}