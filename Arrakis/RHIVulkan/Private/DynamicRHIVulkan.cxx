#include "RHIVulkan/Public/DynamicRHIVulkan.h"

#include <cassert>

#ifdef ARRAKIS_WINDOWS
#    include "Common/windows_h_wrapper.h"
#endif

#include "RHIVulkan/Public/BufferVulkan.h"
#include "RHIVulkan/Public/CommandBufferVulkan.h"
#include "RHIVulkan/Public/CommandQueueVulkan.h"
#include "RHIVulkan/Public/DebugVulkan.h"
#include "RHIVulkan/Public/DescriptorPoolVulkan.h"
#include "RHIVulkan/Public/DescriptorSetLayoutVulkan.h"
#include "RHIVulkan/Public/DescriptorSetVulkan.h"
#include "RHIVulkan/Public/DescriptorWriteVulkan.h"
#include "RHIVulkan/Public/PipelineLayoutVulkan.h"
#include "RHIVulkan/Public/PipelineVulkan.h"
#include "RHIVulkan/Public/QueueManagerVulkan.h"
#include "RHIVulkan/Public/RHIContextVulkan.h"
#include "RHIVulkan/Public/RenderContextVulkan.h"
#include "RHIVulkan/Public/ShaderStageInfoVulkan.h"
#include "RHIVulkan/Public/WindowVulkan.h"

DynamicRHIVulkan::DynamicRHIVulkan()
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

void DynamicRHIVulkan::RHICreateSmaplerState() {
}

void DynamicRHIVulkan::RHICreateRasterizerState() {
}

void DynamicRHIVulkan::RHICreateBlendState() {
}

void DynamicRHIVulkan::RHIDepthStencilState() {
}

void DynamicRHIVulkan::RHICreateVertexShader() {
}

void DynamicRHIVulkan::RHICreateTessControlShader() {
}

void DynamicRHIVulkan::RHICreateTessEvalShader() {
}

void DynamicRHIVulkan::RHICreateGeometryShader() {
}

void DynamicRHIVulkan::RHICreatePixelShader() {
}

void DynamicRHIVulkan::RHICreateFragmentShader() {
}

void DynamicRHIVulkan::RHICreateComputeShader() {
}

void DynamicRHIVulkan::RHICreateComputeFence() {
}

void DynamicRHIVulkan::RHICreateGraphicsPipelineState() {
}

void DynamicRHIVulkan::RHICreateIndexBuffer() {
}

void DynamicRHIVulkan::RHICreateVertexBuffer() {
}

void DynamicRHIVulkan::RHICreateSampler() {
}

void DynamicRHIVulkan::RHICreateTexture() {
}

void DynamicRHIVulkan::RHICreateTexture3D() {
}

void DynamicRHIVulkan::RHICreateTexture2D() {
}

void DynamicRHIVulkan::RHICreateTexture2DArray() {
}

void DynamicRHIVulkan::RHICreateShaderResourceView() {
}

void DynamicRHIVulkan::RHIUpdateTexture2D() {
}

void DynamicRHIVulkan::RHIUpdateTexture3D() {
}

UniquePtr<Window> DynamicRHIVulkan::RHICreateWindow(uint32_t aWidth, uint32_t aHeight,
                                                                  const char* aTitle,
                                                                  void* aWindow) {
    return makeUnique<WindowVulkan>(aTitle, aWidth, aHeight);
}

void DynamicRHIVulkan::RHIResizeViewport() {
}

UniquePtr<RHIContext> DynamicRHIVulkan::RHISetContext(Window* aWindow) {
    auto vRenderContext = RHIGetDefaultContext();
    auto vRenderContext_RawPtr = vRenderContext.get();
    UniquePtr<RHIContext> vContext{
      static_cast<RHIContext*>(new RHIContextVulkan(std::move(vRenderContext)))};
    aWindow->mContext = vContext.get();
    vRenderContext_RawPtr->RHISetSurface(aWindow);
    return vContext;
}

QueueManager* DynamicRHIVulkan::RHIRetriveQueueManager() {
    return mDevice->GetQueueManager();
}

void DynamicRHIVulkan::RHISuspendRendering() {
}

void DynamicRHIVulkan::RHIResumeRendering() {
}

bool DynamicRHIVulkan::RHIIsRenderingSuspended() {
    return false;
}
DescriptorSet* DynamicRHIVulkan::RHICreateDescriptorSet(
  const DescriptorPool* aPool, const DescriptorSetLayout* aLayout,
  const uint32_t aCount) {
    return new DescriptorSetVulkan(
      mDevice, static_cast<const DescriptorPoolVulkan*>(aPool),
      static_cast<const DescriptorSetLayoutVulkan*>(aLayout), aCount);
}

UniquePtr<DescriptorSetLayout> DynamicRHIVulkan::RHICreateDescriptorSetLayout(
  const uint32_t aBindingCount, const std::vector<BufferType> aTypes,
  const ShaderStage aStage) {
    return makeUnique<DescriptorSetLayoutVulkan>(mDevice, aTypes, aBindingCount, aStage);
}

UniquePtr<DescriptorPool> DynamicRHIVulkan::RHICreateDescriptorPool(
  const uint32_t aSize) {
    return makeUnique<DescriptorPoolVulkan>(mDevice, aSize);
}

void DynamicRHIVulkan::RHICreateBuffer(const Buffer& aBuffer, uint64_t aSize) {
    //do nothing;
}

UniquePtr<Buffer> DynamicRHIVulkan::RHICreateBuffer(const BufferType& aType,
                                                                  const uint32_t& aDescriptorIndex,
                                                                  const uint32_t& aBindingIndex,
                                                                  BufferBlock* aBlock,
                                                                  uint64_t aSize) {
    return makeUnique<BufferVulkan>(mDevice, aType, aDescriptorIndex, aBindingIndex, aBlock,
                                           aSize);
}

UniquePtr<Buffer> DynamicRHIVulkan::RHICreateUniformBuffer(
  const BufferType& aType, const uint32_t& aLocation, BufferBlock* aBlock,
  uint64_t aSize) {
    return makeUnique<BufferVulkan>(mDevice, aType, aLocation, aBlock, aSize);
}

UniquePtr<PipelineLayout> DynamicRHIVulkan::RHICreatePipelineLayout(
  DescriptorSetLayout* aLayout) {
    return makeUnique<PipelineLayoutVulkan>(
      mDevice, static_cast<DescriptorSetLayoutVulkan*>(aLayout));
}

UniquePtr<PipelineLayout> DynamicRHIVulkan::RHICreatePipelineLayout(
  const std::vector<UniquePtr<DescriptorSetLayout>>& aLayouts) {
    std::vector<DescriptorSetLayoutVulkan*> vLayouts;  //really dodgy
    for (const auto& layout : aLayouts)
        vLayouts.push_back(static_cast<DescriptorSetLayoutVulkan*>(layout.get()));

    return makeUnique<PipelineLayoutVulkan>(mDevice, vLayouts);
}

UniquePtr<ShaderStageInfo> DynamicRHIVulkan::RHICreateShaderStage(
  const ShaderTransformed* aShader) {
    return makeUnique<ShaderStageInfoVulkan>(mDevice, aShader);
}

UniquePtr<ShaderStageInfo> DynamicRHIVulkan::RHICreateShaderStage(
  const char* aSrcPath) {
    return makeUnique<ShaderStageInfoVulkan>(mDevice, aSrcPath);
}

UniquePtr<ShaderStageInfo> DynamicRHIVulkan::RHICreateShaderStage(
  std::vector<uint32_t>& aSPIRSource) {
    return makeUnique<ShaderStageInfoVulkan>(mDevice, aSPIRSource);
}

void DynamicRHIVulkan::RHICreateRenderPass() {
}

void DynamicRHIVulkan::RHIGetSupportResolution() {
}

void DynamicRHIVulkan::RHIExecuteCommandList() {
}

UniquePtr<ComputeContext> DynamicRHIVulkan::RHIGetDefaultComputeContext() {
    return nullptr;
}

UniquePtr<RenderContext> DynamicRHIVulkan::RHIGetDefaultContext() {
    return makeUnique<RenderContextVulkan>(this);
}

UniquePtr<Pipeline> DynamicRHIVulkan::RHICreatePipeline(
  RHIContext* aContext, Pipeline::PipelineType aType, PipelineLayout* aLayout,
  std::vector<UniquePtr<ShaderStageInfo>>&& aInfo) {
    std::vector<UniquePtr<ShaderStageInfoVulkan>> vStages(aInfo.size());
    for (uint32_t i = 0; i < aInfo.size(); ++i) {
        vStages[i] = UniquePtr<ShaderStageInfoVulkan>{
          static_cast<ShaderStageInfoVulkan*>(aInfo[i].release())};
    }
    // for (auto& layout : aInfo)
    //     vStages.push_back(static_cast<ShaderStageInfoVulkan*>(layout));
    return makeUnique<PipelineVulkan>(mDevice, aContext, aType,
                                             static_cast<PipelineLayoutVulkan*>(aLayout),
                                             std::move(vStages));
}

UniquePtr<DescriptorWrite> DynamicRHIVulkan::RHICreateDescriptorWrite() {
    return makeUnique<DescriptorWriteVulkan>(mDevice);
}

UniquePtr<CommandBuffer> DynamicRHIVulkan::RHICreateCommandBuffer(
  CommandQueue* aQueue) {
    return makeUnique<CommandBufferVulkan>(mDevice,
                                                  static_cast<CommandQueueVulkan*>(aQueue));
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

void DynamicRHIVulkan::RHIInit(Window* aWindow) {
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

void DynamicRHIVulkan::InitInstance(Window* aWindow) {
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

        UniquePtr<DeviceVulkan> vDevice = makeUnique<DeviceVulkan>(gHasMultiAdapter);
        vDevice->CreateDevice();
        mDevices.push_back(std::move(vDevice));
        mDevice = mDevices[0].get();
        mDevice->CreateDeviceGroup(reinterpret_cast<VkInstance>(mInstance));
#else
        uint32_t vIndex = 0;
        for (const auto& vPhysDevice : vPhysicalDevices) {
            UniquePtr<DeviceVulkan> vDevice = makeUnique<DeviceVulkan>(vPhysDevice);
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

void DynamicRHIVulkan::CreateInstance(Window* aWindow) {
    VkResult U_ASSERT_ONLY vResult;

    VkApplicationInfo vApplicationInfo = {};
    vApplicationInfo.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
    vApplicationInfo.pNext = nullptr;
    vApplicationInfo.pApplicationName = "";
    vApplicationInfo.applicationVersion = 0;
    vApplicationInfo.pEngineName = "";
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
    WindowVulkan* vWindow = static_cast<WindowVulkan*>(aWindow);
    vWindow->CreateSurface(reinterpret_cast<VkInstance>(mInstance));
}

void DynamicRHIVulkan::LoadVulkanFunctions(void* _aInstance) const {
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

void DynamicRHIVulkan::RHIShutdown() {
}

DynamicRHIVulkan::~DynamicRHIVulkan() {
    FreeVulkanDynamicLibrary(mVulkanModule);
    //TODO put this in a wrapper to be deleted after device is deleted
    // vkDestroyInstance(reinterpret_cast<VkInstance&>(mInstance), nullptr);
}