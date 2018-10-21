#include "RHIVulkan/Public/ArrakisDynamicRHIVulkan.h"

#include <cassert>

#ifdef ARRAKIS_WINDOWS
#    include "Common/windows_h_wrapper.h"
#endif

#include "RHIVulkan/Public/ArrakisBufferVulkan.h"
#include "RHIVulkan/Public/ArrakisCommandBufferVulkan.h"
#include "RHIVulkan/Public/ArrakisCommandQueueVulkan.h"
#include "RHIVulkan/Public/ArrakisDebugVulkan.h"
#include "RHIVulkan/Public/ArrakisDescriptorPoolVulkan.h"
#include "RHIVulkan/Public/ArrakisDescriptorSetLayoutVulkan.h"
#include "RHIVulkan/Public/ArrakisDescriptorSetVulkan.h"
#include "RHIVulkan/Public/ArrakisDescriptorWriteVulkan.h"
#include "RHIVulkan/Public/ArrakisPipelineLayoutVulkan.h"
#include "RHIVulkan/Public/ArrakisPipelineVulkan.h"
#include "RHIVulkan/Public/ArrakisQueueManagerVulkan.h"
#include "RHIVulkan/Public/ArrakisRHIContextVulkan.h"
#include "RHIVulkan/Public/ArrakisRenderContextVulkan.h"
#include "RHIVulkan/Public/ArrakisShaderStageInfoVulkan.h"
#include "RHIVulkan/Public/ArrakisWindowVulkan.h"

ArrakisDynamicRHIVulkan::ArrakisDynamicRHIVulkan()
  : mInstance(),
    mVulkanModule(nullptr),
    mInstanceExtensions(),
    mInstanceLayers(),
    mViewports(),
    mDevices(),
    mDevice(nullptr),
    mApplicationName(),
    mPresentCount(0) {
}

void ArrakisDynamicRHIVulkan::RHICreateSmaplerState() {
}

void ArrakisDynamicRHIVulkan::RHICreateRasterizerState() {
}

void ArrakisDynamicRHIVulkan::RHICreateBlendState() {
}

void ArrakisDynamicRHIVulkan::RHIDepthStencilState() {
}

void ArrakisDynamicRHIVulkan::RHICreateVertexShader() {
}

void ArrakisDynamicRHIVulkan::RHICreateTessControlShader() {
}

void ArrakisDynamicRHIVulkan::RHICreateTessEvalShader() {
}

void ArrakisDynamicRHIVulkan::RHICreateGeometryShader() {
}

void ArrakisDynamicRHIVulkan::RHICreatePixelShader() {
}

void ArrakisDynamicRHIVulkan::RHICreateFragmentShader() {
}

void ArrakisDynamicRHIVulkan::RHICreateComputeShader() {
}

void ArrakisDynamicRHIVulkan::RHICreateComputeFence() {
}

void ArrakisDynamicRHIVulkan::RHICreateGraphicsPipelineState() {
}

void ArrakisDynamicRHIVulkan::RHICreateIndexBuffer() {
}

void ArrakisDynamicRHIVulkan::RHICreateVertexBuffer() {
}

void ArrakisDynamicRHIVulkan::RHICreateSampler() {
}

void ArrakisDynamicRHIVulkan::RHICreateTexture() {
}

void ArrakisDynamicRHIVulkan::RHICreateTexture3D() {
}

void ArrakisDynamicRHIVulkan::RHICreateTexture2D() {
}

void ArrakisDynamicRHIVulkan::RHICreateTexture2DArray() {
}

void ArrakisDynamicRHIVulkan::RHICreateShaderResourceView() {
}

void ArrakisDynamicRHIVulkan::RHIUpdateTexture2D() {
}

void ArrakisDynamicRHIVulkan::RHIUpdateTexture3D() {
}

UniquePtr<ArrakisWindow> ArrakisDynamicRHIVulkan::RHICreateWindow(uint32_t aWidth, uint32_t aHeight,
                                                                  const char* aTitle,
                                                                  void* aWindow) {
    return makeUnique<ArrakisWindowVulkan>(aTitle, aWidth, aHeight);
}

void ArrakisDynamicRHIVulkan::RHIResizeViewport() {
}

UniquePtr<ArrakisRHIContext> ArrakisDynamicRHIVulkan::RHISetContext(ArrakisWindow* aWindow) {
    auto vRenderContext = RHIGetDefaultContext();
    auto vRenderContext_RawPtr = vRenderContext.get();
    UniquePtr<ArrakisRHIContext> vContext{
      static_cast<ArrakisRHIContext*>(new ArrakisRHIContextVulkan(std::move(vRenderContext)))};
    aWindow->mContext = vContext.get();
    vRenderContext_RawPtr->RHISetSurface(aWindow);
    return vContext;
}

ArrakisQueueManager* ArrakisDynamicRHIVulkan::RHIRetriveQueueManager() {
    return mDevice->GetQueueManager();
}

void ArrakisDynamicRHIVulkan::RHISuspendRendering() {
}

void ArrakisDynamicRHIVulkan::RHIResumeRendering() {
}

bool ArrakisDynamicRHIVulkan::RHIIsRenderingSuspended() {
    return false;
}
ArrakisDescriptorSet* ArrakisDynamicRHIVulkan::RHICreateDescriptorSet(
  const ArrakisDescriptorPool* aPool, const ArrakisDescriptorSetLayout* aLayout,
  const uint32_t aCount) {
    return new ArrakisDescriptorSetVulkan(
      mDevice, static_cast<const ArrakisDescriptorPoolVulkan*>(aPool),
      static_cast<const ArrakisDescriptorSetLayoutVulkan*>(aLayout), aCount);
}

UniquePtr<ArrakisDescriptorSetLayout> ArrakisDynamicRHIVulkan::RHICreateDescriptorSetLayout(
  const uint32_t aBindingCount, const std::vector<ArrakisBufferType> aTypes,
  const ArrakisShaderStage aStage) {
    return makeUnique<ArrakisDescriptorSetLayoutVulkan>(mDevice, aTypes, aBindingCount, aStage);
}

UniquePtr<ArrakisDescriptorPool> ArrakisDynamicRHIVulkan::RHICreateDescriptorPool(
  const uint32_t aSize) {
    return makeUnique<ArrakisDescriptorPoolVulkan>(mDevice, aSize);
}

void ArrakisDynamicRHIVulkan::RHICreateBuffer(const ArrakisBuffer& aBuffer, uint64_t aSize) {
    //do nothing;
}

UniquePtr<ArrakisBuffer> ArrakisDynamicRHIVulkan::RHICreateBuffer(const ArrakisBufferType& aType,
                                                                  const uint32_t& aDescriptorIndex,
                                                                  const uint32_t& aBindingIndex,
                                                                  ArrakisBufferBlock* aBlock,
                                                                  uint64_t aSize) {
    return makeUnique<ArrakisBufferVulkan>(mDevice, aType, aDescriptorIndex, aBindingIndex, aBlock,
                                           aSize);
}

UniquePtr<ArrakisBuffer> ArrakisDynamicRHIVulkan::RHICreateUniformBuffer(
  const ArrakisBufferType& aType, const uint32_t& aLocation, ArrakisBufferBlock* aBlock,
  uint64_t aSize) {
    return makeUnique<ArrakisBufferVulkan>(mDevice, aType, aLocation, aBlock, aSize);
}

UniquePtr<ArrakisPipelineLayout> ArrakisDynamicRHIVulkan::RHICreatePipelineLayout(
  ArrakisDescriptorSetLayout* aLayout) {
    return makeUnique<ArrakisPipelineLayoutVulkan>(
      mDevice, static_cast<ArrakisDescriptorSetLayoutVulkan*>(aLayout));
}

UniquePtr<ArrakisPipelineLayout> ArrakisDynamicRHIVulkan::RHICreatePipelineLayout(
  const std::vector<UniquePtr<ArrakisDescriptorSetLayout>>& aLayouts) {
    std::vector<ArrakisDescriptorSetLayoutVulkan*> vLayouts;  //really dodgy
    for (const auto& layout : aLayouts)
        vLayouts.push_back(static_cast<ArrakisDescriptorSetLayoutVulkan*>(layout.get()));

    return makeUnique<ArrakisPipelineLayoutVulkan>(mDevice, vLayouts);
}

UniquePtr<ArrakisShaderStageInfo> ArrakisDynamicRHIVulkan::RHICreateShaderStage(
  const ArrakisShaderTransformed* aShader) {
    return makeUnique<ArrakisShaderStageInfoVulkan>(mDevice, aShader);
}

UniquePtr<ArrakisShaderStageInfo> ArrakisDynamicRHIVulkan::RHICreateShaderStage(
  const char* aSrcPath) {
    return makeUnique<ArrakisShaderStageInfoVulkan>(mDevice, aSrcPath);
}

UniquePtr<ArrakisShaderStageInfo> ArrakisDynamicRHIVulkan::RHICreateShaderStage(
  std::vector<uint32_t>& aSPIRSource) {
    return makeUnique<ArrakisShaderStageInfoVulkan>(mDevice, aSPIRSource);
}

void ArrakisDynamicRHIVulkan::RHICreateRenderPass() {
}

void ArrakisDynamicRHIVulkan::RHIGetSupportResolution() {
}

void ArrakisDynamicRHIVulkan::RHIExecuteCommandList() {
}

UniquePtr<ArrakisComputeContext> ArrakisDynamicRHIVulkan::RHIGetDefaultComputeContext() {
    return nullptr;
}

UniquePtr<ArrakisRenderContext> ArrakisDynamicRHIVulkan::RHIGetDefaultContext() {
    return makeUnique<ArrakisRenderContextVulkan>(this);
}

UniquePtr<ArrakisPipeline> ArrakisDynamicRHIVulkan::RHICreatePipeline(
  ArrakisRHIContext* aContext, ArrakisPipeline::PipelineType aType, ArrakisPipelineLayout* aLayout,
  std::vector<UniquePtr<ArrakisShaderStageInfo>>&& aInfo) {
    std::vector<UniquePtr<ArrakisShaderStageInfoVulkan>> vStages(aInfo.size());
    for (uint32_t i = 0; i < aInfo.size(); ++i) {
        vStages[i] = UniquePtr<ArrakisShaderStageInfoVulkan>{
          static_cast<ArrakisShaderStageInfoVulkan*>(aInfo[i].release())};
    }
    // for (auto& layout : aInfo)
    //     vStages.push_back(static_cast<ArrakisShaderStageInfoVulkan*>(layout));
    return makeUnique<ArrakisPipelineVulkan>(mDevice, aContext, aType,
                                             static_cast<ArrakisPipelineLayoutVulkan*>(aLayout),
                                             std::move(vStages));
}

UniquePtr<ArrakisDescriptorWrite> ArrakisDynamicRHIVulkan::RHICreateDescriptorWrite() {
    return makeUnique<ArrakisDescriptorWriteVulkan>(mDevice);
}

UniquePtr<ArrakisCommandBuffer> ArrakisDynamicRHIVulkan::RHICreateCommandBuffer(
  ArrakisCommandQueue* aQueue) {
    return makeUnique<ArrakisCommandBufferVulkan>(mDevice,
                                                  static_cast<ArrakisCommandQueueVulkan*>(aQueue));
}

static void FreeVulkanDynamicLibrary(void* vulkanModule) {
#ifdef ARRAKIS_WINDOWS
    if (vulkanModule != nullptr) {
        ::FreeLibrary(static_cast<HMODULE>(vulkanModule));
    }
#else
    throw "Unsupported";
#endif
}

static void LoadBaseVulkanFunctions(void* vulkanModule) {
#ifdef ARRAKIS_WINDOWS
    vkEnumerateInstanceExtensionProperties =
      reinterpret_cast<PFN_vkEnumerateInstanceExtensionProperties>(GetProcAddress(
        static_cast<HMODULE>(vulkanModule), "vkEnumerateInstanceExtensionProperties"));
    vkEnumerateInstanceLayerProperties = reinterpret_cast<PFN_vkEnumerateInstanceLayerProperties>(
      GetProcAddress(static_cast<HMODULE>(vulkanModule), "vkEnumerateInstanceLayerProperties"));
    vkCreateInstance = reinterpret_cast<PFN_vkCreateInstance>(
      GetProcAddress(static_cast<HMODULE>(vulkanModule), "vkCreateInstance"));
    vkGetInstanceProcAddr = reinterpret_cast<PFN_vkGetInstanceProcAddr>(
      GetProcAddress(static_cast<HMODULE>(vulkanModule), "vkGetInstanceProcAddr"));
    vkGetDeviceProcAddr = reinterpret_cast<PFN_vkGetDeviceProcAddr>(
      GetProcAddress(static_cast<HMODULE>(vulkanModule), "vkGetDeviceProcAddr"));
#else
    throw "Unsupported";
#endif
}

static void* LoadVulkanDynamicLibrary() {
#ifdef ARRAKIS_WINDOWS
    auto vulkanModule =
      ::LoadLibraryW(L"vulkan-1.dll");  //TODO: we need to have a TEXT macro or STR macro or smt
    return vulkanModule;
#else
    throw "Unsupported";
#endif
}

void ArrakisDynamicRHIVulkan::RHIInit(ArrakisWindow* aWindow) {
    mVulkanModule = LoadVulkanDynamicLibrary();
    if (mVulkanModule == nullptr) {
        //TODO: Handle errors and log warnings etc... not needed for proto
        return;
    }
    if (!gIsRHIInitialized) {
        LoadBaseVulkanFunctions(mVulkanModule);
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

        UniquePtr<ArrakisDeviceVulkan> vDevice = makeUnique<ArrakisDeviceVulkan>(gHasMultiAdapter);
        vDevice->CreateDevice();
        mDevices.push_back(std::move(vDevice));
        mDevice = mDevices[0].get();
        mDevice->CreateDeviceGroup(reinterpret_cast<VkInstance>(mInstance));
#else
        uint32_t vIndex = 0;
        for (const auto& vPhysDevice : vPhysicalDevices) {
            UniquePtr<ArrakisDeviceVulkan> vDevice = makeUnique<ArrakisDeviceVulkan>(vPhysDevice);
            vDevice->CreateDevice();
            mDevices.push_back(std::move(vDevice));
            vIndex++;
        }
        if (mDevice == nullptr && mDevices.size() > 0) {
            mDevice = mDevices[0].get();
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

    vkDestroySwapchainKHR = reinterpret_cast<PFN_vkDestroySwapchainKHR>(
      vkGetInstanceProcAddr(aInstance, "vkDestroySwapchainKHR"));

#else
    throw "Unsupported";
#endif
}

void ArrakisDynamicRHIVulkan::RHIShutdown() {
}

ArrakisDynamicRHIVulkan::~ArrakisDynamicRHIVulkan() {
    FreeVulkanDynamicLibrary(mVulkanModule);
    //TODO put this in a wrapper to be deleted after device is deleted
    // vkDestroyInstance(reinterpret_cast<VkInstance&>(mInstance), nullptr);
}