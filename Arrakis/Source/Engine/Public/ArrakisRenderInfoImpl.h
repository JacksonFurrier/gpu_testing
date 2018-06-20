#pragma once

#define GLM_FORCE_RADIANS
#define GLM_FORCE_DEPTH_ZERO_TO_ONE
#include "glm/glm.hpp"
#include <glm/gtc/matrix_transform.hpp>

#if defined(NDEBUG) && defined(__GNUC__)
#define U_ASSERT_ONLY __attribute__((unused))
#else
#define U_ASSERT_ONLY
#endif

#define VK_USE_PLATFORM_WIN32_KHR

#include <iostream>
#include <vector>
#include <string>
#include <queue>
#include <array>

#include <vulkan/vulkan.h>
#include <SPIRV/GlslangToSpv.h>
#include "ArrakisRenderConnection.h"

#include "ArrakisBackbuffer.h"
#include "ArrakisShaderManagerVulkan.h"
#include "ArrakisRenderingPrimitiveVulkan.h"
#include "ArrakisCamera.h"
#include "ArrakisRenderContextVulkan.h"

#include "ArrakisRenderImagesVulkan.h"

#define ARRAKIS_DEBUG_VK
#include "ArrakisDebugVulkan.h"

class ArrakisRenderInfoImpl{
public:
    struct LayerProperties{
        VkLayerProperties mProperties;
        std::vector<VkExtensionProperties> mExtensions;
    };

    struct ExtensionNames{
        std::vector<const char*> mDeviceExtensions;
        std::vector<const char*> mInstanceExtensions;
    };

    typedef std::shared_ptr<ArrakisRenderConnection> tConnectionPtr;
    typedef std::shared_ptr<const ArrakisRenderConnection> tConstConnectionPtr;

    typedef LayerProperties tLayerProperties;
    typedef ExtensionNames tExtensionNames;
    typedef std::vector<tLayerProperties> tInstanceLayerProperties;
    typedef VkInstance tInstance;
       
    explicit ArrakisRenderInfoImpl(const std::string& aApplicationName)
        :  //many-many hard coded stuff
        mApplicationName(aApplicationName), mInstanceLayerProperties(), mEnabledLayerNames(0),
        mInstance(nullptr), mGPUs(0), mQueueProperties(0), mQueueCount(0), mGraphicsQueueFamilyIndex(0),
        mSurface(nullptr),
        mBackbufferCount(2), 
        mShaderManager(std::make_shared<ArrakisShaderManagerVulkan>()), mUsePushConstants(false) //doesnt fit multipass design needs to change
	{
	}

    ArrakisRenderInfoImpl(const std::string& aApplicationName, ArrakisRenderContextVulkan::tPtr aRenderContext)
        : mRenderContext(aRenderContext), mApplicationName(aApplicationName), mInstanceLayerProperties(), mEnabledLayerNames(0),
          mInstance(nullptr), mGPUs(0), mQueueProperties(0), mQueueCount(0), mGraphicsQueueFamilyIndex(0),
          mSurface(nullptr),
          mBackbufferCount(2),
          mShaderManager(std::make_shared<ArrakisShaderManagerVulkan>()), mUsePushConstants(false)
    {        
    }

    void InitInstanceLayers()
    {
#ifdef U_ASSERT_ONLY
        mEnabledLayerNames.push_back("VK_LAYER_LUNARG_standard_validation");
		mEnabledLayerNames.push_back("VK_LAYER_RENDERDOC_Capture");
#else
#endif
    }

    VkResult InitGlobalLayerProperties()
	{
        uint32_t vInstanceLayerCount;

        std::vector<VkLayerProperties> vProperties;
        tLayerProperties vLayerProperties;

        VkResult vResult;
        
		do {
			vResult = vkEnumerateInstanceLayerProperties(&vInstanceLayerCount, NULL);

            if (vResult){
                return vResult;
            }
                    
			if (vInstanceLayerCount == 0) {
				return VK_SUCCESS;
			}
            
            vProperties.resize(vInstanceLayerCount);

			vResult = vkEnumerateInstanceLayerProperties(&vInstanceLayerCount, vProperties.data());
		} while (vResult == VK_INCOMPLETE);

		
		for(uint32_t vIndex = 0; vIndex < vInstanceLayerCount; vIndex++) { //leave c++11 for loops for now

			tLayerProperties vLayerProps;
            vLayerProps.mProperties = vProperties[vIndex];
			vResult = InitGlobalExtensionProperties(vLayerProps);

            if (vResult){
                return vResult;
            }
				
			mInstanceLayerProperties.push_back(vLayerProps);
		}

        InitInstanceLayers();
        InitInstanceExtensionNames();
        InitDeviceExtensionNames();

        return vResult;
	}

    VkResult InitInstance()
    {
        VkResult U_ASSERT_ONLY vResult;

        VkApplicationInfo vApplicationInfo = {};
        vApplicationInfo.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
        vApplicationInfo.pNext = NULL;
        vApplicationInfo.pApplicationName = mApplicationName.c_str();
        vApplicationInfo.applicationVersion = 1;
        vApplicationInfo.pEngineName = mApplicationName.c_str();
        vApplicationInfo.engineVersion = 1;
		//vApplicationInfo.apiVersion = nullptr;//VK_API_VERSION;

        VkInstanceCreateInfo vInstanceInfo = {};
        vInstanceInfo.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
        vInstanceInfo.pNext = NULL;
        vInstanceInfo.flags = 0;
        vInstanceInfo.pApplicationInfo = &vApplicationInfo;

        vInstanceInfo.enabledLayerCount = static_cast<uint32_t>(mEnabledLayerNames.size());
        vInstanceInfo.ppEnabledLayerNames = mEnabledLayerNames.size() ? mEnabledLayerNames.data() : nullptr;

        vInstanceInfo.enabledExtensionCount = mExtensionNames.mInstanceExtensions.size(); //not good                
        vInstanceInfo.ppEnabledExtensionNames = mExtensionNames.mInstanceExtensions.size() ? mExtensionNames.mInstanceExtensions.data() : nullptr;

        mInstance = VK_NULL_HANDLE;
        vResult = vkCreateInstance(&vInstanceInfo, NULL, &mInstance);
        assert(vResult == VK_SUCCESS);

        VkDebugReportFlagsEXT vDebugReportFlags = VK_DEBUG_REPORT_ERROR_BIT_EXT |
                                                  VK_DEBUG_REPORT_WARNING_BIT_EXT |
                                                  VK_DEBUG_REPORT_PERFORMANCE_WARNING_BIT_EXT;

        vkdebug::vkSetupDebugging(mInstance, vDebugReportFlags, VK_NULL_HANDLE);

        return vResult; 
    }

    VkResult InitEnumerateDevices(uint32_t aGPUCount = 1)
    {
        uint32_t const U_ASSERT_ONLY vReqCount = aGPUCount;
        VkResult vResult = vkEnumeratePhysicalDevices(mInstance, &aGPUCount, NULL);

        assert(aGPUCount);

        mGPUs.resize(aGPUCount);

        vResult = vkEnumeratePhysicalDevices(mInstance, &aGPUCount, mGPUs.data());

        assert(!vResult && aGPUCount >= vReqCount);

        vkGetPhysicalDeviceQueueFamilyProperties(mGPUs[0], &mQueueCount, NULL);
        assert(mQueueCount >= 1);

        mQueueProperties.resize(mQueueCount);
        vkGetPhysicalDeviceQueueFamilyProperties(mGPUs[0], &mQueueCount, mQueueProperties.data());
        assert(mQueueCount >= 1);

        int vSimulateQueueFamily = -1;
        int vPresentQueueFamily = -1;

        for (uint32_t vIndex = 0; vIndex < mQueueCount; vIndex++)
        {
            const VkQueueFamilyProperties& vQueue = mQueueProperties[vIndex];

            // requires only GRAPHICS for game queues
            const VkFlags vSimulateQueueFlags = VK_QUEUE_GRAPHICS_BIT;			

            if (vSimulateQueueFamily < 0 && ((vQueue.queueFlags & vSimulateQueueFlags) == vSimulateQueueFlags)){
                vSimulateQueueFamily = vIndex;
            }

            if (vPresentQueueFamily < 0){
                vPresentQueueFamily = vIndex;
            }

            if (vSimulateQueueFamily >= 0 && vPresentQueueFamily >= 0)
            {
				mSimulateQueueFamily = vSimulateQueueFamily;
				mRenderContext->mPresentQueueFamily = vPresentQueueFamily;		
                break;
            }            
                
        }

        vkGetPhysicalDeviceMemoryProperties(mGPUs[0], &mMemoryProperties);       
        for (uint32_t vIndex = 0; vIndex < mMemoryProperties.memoryTypeCount; vIndex++) {
            mRenderContext->mMemoryFlags.push_back(mMemoryProperties.memoryTypes[vIndex].propertyFlags);
        }

        vkGetPhysicalDeviceProperties(mGPUs[0], &mRenderContext->mGPUProperties);
        mRenderContext->mPhysicalDevice = mGPUs[0];

		if(mComputeEnabled)
			InitCompute();

        if (mTransferQueueEnabled)
            InitTransferQueue();

        InitGraphics();

        /*VkFormatFeatureFlags features = VK_FORMAT_FEATURE_SAMPLED_IMAGE_BIT | VK_FORMAT_FEATURE_STORAGE_IMAGE_BIT;
        for (uint32_t i = 0; i < 185; ++i) {
            VkFormatProperties props;
            vkGetPhysicalDeviceFormatProperties(mRenderContext->mPhysicalDevice, VkFormat(i), &props);
            if ((props.linearTilingFeatures & features) != features || (props.optimalTilingFeatures  & features) != features) {
                std::cout << i << std::endl;
            }
        }*/

        return vResult;
    }
private:

	void InitCompute() //looking for compute caps
	{
		const VkFlags vComputeQueueFlags = VK_QUEUE_COMPUTE_BIT;
		const VkFlags vGraphicsQueueFlags = VK_QUEUE_GRAPHICS_BIT;	

		int vComputeQueueIndex = -1;
		bool vDedicatedComputeQueueFound = false;

		for (uint32_t vIndex = 0; vIndex < mQueueCount; ++vIndex) {

			const VkQueueFamilyProperties& vQueue = mQueueProperties[vIndex];

			if (vComputeQueueIndex < 0 && ((vQueue.queueFlags & vGraphicsQueueFlags) == 0) && ((vQueue.queueFlags & vComputeQueueFlags) == vComputeQueueFlags) ) {
				vComputeQueueIndex = mRenderContext->mComputeQueueFamily = vIndex;
				vDedicatedComputeQueueFound = true;
			}
		}

		if (!vDedicatedComputeQueueFound) { //if no dedicated compute queue found then use the first that supports it
			for (uint32_t vIndex = 0; vIndex < mQueueCount; ++vIndex) {

				const VkQueueFamilyProperties& vQueue = mQueueProperties[vIndex];

				if (vComputeQueueIndex < 0 && ((vQueue.queueFlags & vComputeQueueFlags) == vComputeQueueFlags)) {
					vComputeQueueIndex = mRenderContext->mComputeQueueFamily = vIndex;
					vDedicatedComputeQueueFound = true;
					break;
				}
			}
		}
		
		assert(vDedicatedComputeQueueFound); //compute is mandatory
	}

    void InitGraphics() //looking for compute caps
	{
		const VkFlags vGraphicsQueueFlags = VK_QUEUE_GRAPHICS_BIT;	

		int vGraphicsQueueIndex = -1;
        for (uint32_t vIndex = 0; vIndex < mQueueCount; ++vIndex) {

            const VkQueueFamilyProperties& vQueue = mQueueProperties[vIndex];

            if (vGraphicsQueueIndex < 0 && ((vQueue.queueFlags & vGraphicsQueueFlags) == vGraphicsQueueFlags)) {
                vGraphicsQueueIndex = mRenderContext->mGraphicsQueueFamily = vIndex;
                break;
            }
        }
		
		assert(vGraphicsQueueIndex >= 0);
	}

    void InitTransferQueue() /// TODO : test new function
	{
        const VkFlags vComputeQueueFlags = VK_QUEUE_COMPUTE_BIT;
        const VkFlags vGraphicsQueueFlags = VK_QUEUE_GRAPHICS_BIT;
        const VkFlags vTransferQueueFlags = VK_QUEUE_TRANSFER_BIT;

        int vTransferQueueIndex = -1;
        bool vDedicatedComputeQueueFound = false;

        for (uint32_t vIndex = 0; vIndex < mQueueCount; ++vIndex) {

            const VkQueueFamilyProperties& vQueue = mQueueProperties[vIndex];

            bool vExcludedQueueTypes = ((vQueue.queueFlags & vGraphicsQueueFlags) == 0) && ((vQueue.queueFlags & vComputeQueueFlags) == 0);

            if (vTransferQueueIndex < 0 && vExcludedQueueTypes && ((vQueue.queueFlags & vTransferQueueFlags) == vTransferQueueFlags)) {
                mRenderContext->mTransferQueueFamily = vIndex;
                vDedicatedComputeQueueFound = true;
            }
        }

        if (!vDedicatedComputeQueueFound) { //if no dedicated compute queue found then use the first that supports it
            for (uint32_t vIndex = 0; vIndex < mQueueCount; ++vIndex) {

                const VkQueueFamilyProperties& vQueue = mQueueProperties[vIndex];

                if (vTransferQueueIndex < 0 && ((vQueue.queueFlags & vComputeQueueFlags) == vComputeQueueFlags)) {
                    mRenderContext->mTransferQueueFamily = vIndex;
                    vDedicatedComputeQueueFound = true;
                    break;
                }
            }
        }

        assert(vDedicatedComputeQueueFound); //compute is mandatory
	}

public:

    void InitSwapchainExtension(const ArrakisRenderConnection& aRenderConnection) //interesting
    {        
        VkResult U_ASSERT_ONLY vResult;
    
        VkWin32SurfaceCreateInfoKHR vCreateInfo = {};
        vCreateInfo.sType = VK_STRUCTURE_TYPE_WIN32_SURFACE_CREATE_INFO_KHR;
        vCreateInfo.pNext = NULL;
        
        vCreateInfo.hinstance = aRenderConnection.mConnection;
        vCreateInfo.hwnd = aRenderConnection.mWindow;
        
        vResult = vkCreateWin32SurfaceKHR(mInstance, &vCreateInfo, NULL, &mSurface);
        assert(vResult == VK_SUCCESS);

        VkBool32* vSupportsPresent = new VkBool32[mQueueCount * sizeof(VkBool32)]; //hope it works

        for (uint32_t vIndex = 0; vIndex < mQueueCount; vIndex++) {
            vkGetPhysicalDeviceSurfaceSupportKHR(mGPUs[0], vIndex, mSurface, &vSupportsPresent[vIndex]);
        }
            
        uint32_t vGraphicsQueueNodeIndex = UINT32_MAX;
        for (uint32_t i = 0; i < mQueueCount; i++) {
            if ((mQueueProperties[i].queueFlags & VK_QUEUE_GRAPHICS_BIT) != 0) {

                if (vSupportsPresent[i] == VK_TRUE) {
                    vGraphicsQueueNodeIndex = i;
                    break;
                }

            }
        }
        delete[] vSupportsPresent;

    
        if (vGraphicsQueueNodeIndex == UINT32_MAX) {
            std::cout<< "Could not find a queue that supports both graphics and present"<<std::endl;
            exit(-1);
        }

        mGraphicsQueueFamilyIndex = vGraphicsQueueNodeIndex;

        uint32_t vFormatCount;
        vResult = vkGetPhysicalDeviceSurfaceFormatsKHR(mGPUs[0], mSurface, &vFormatCount, NULL);
        assert(vResult == VK_SUCCESS);
        
        VkSurfaceFormatKHR* vSurfFormats = new VkSurfaceFormatKHR[vFormatCount * sizeof(VkSurfaceFormatKHR)];// might not work

        vResult = vkGetPhysicalDeviceSurfaceFormatsKHR(mGPUs[0], mSurface, &vFormatCount, vSurfFormats);
        assert(vResult == VK_SUCCESS);
        
        if (vFormatCount == 1 && vSurfFormats[0].format == VK_FORMAT_UNDEFINED) {
            mRenderContext->mFormat = VK_FORMAT_B8G8R8A8_UNORM;
        }
        else {
            assert(vFormatCount >= 1);
            mRenderContext->mFormat = vSurfFormats[0].format;
        }
    }

    VkResult InitDevice() //DEVICE QUEUE PRIORITIES NEED TO BE CLEANED
    {
        VkResult vResult;
        
		std::array<float, 3> vQueuePriorities{ 0.0, 1.0f, 1.0f };

		std::array<VkDeviceQueueCreateInfo, 3>  vQueueInfos = {};

		vQueueInfos[0].sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO;
		vQueueInfos[0].pNext = nullptr;
		vQueueInfos[0].queueCount = 1;
		vQueueInfos[0].pQueuePriorities = &vQueuePriorities[0];
		vQueueInfos[0].queueFamilyIndex = mGraphicsQueueFamilyIndex;

		if (mComputeEnabled) {
			vQueueInfos[1].sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO;
			vQueueInfos[1].pNext = nullptr;
			vQueueInfos[1].queueCount = 1;
			vQueueInfos[1].pQueuePriorities = &vQueuePriorities[1];
			vQueueInfos[1].queueFamilyIndex = mRenderContext->mComputeQueueFamily;
		}

        if (mTransferQueueEnabled) {
            vQueueInfos[2].sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO;
            vQueueInfos[2].pNext = nullptr;
            vQueueInfos[2].queueCount = 1;
            vQueueInfos[2].pQueuePriorities = &vQueuePriorities[2];
            vQueueInfos[2].queueFamilyIndex = mRenderContext->mTransferQueueFamily;
        }
		

        uint32_t vQueueCount = 1;

        if (mComputeEnabled)
            ++vQueueCount;

        if (mTransferQueueEnabled)
            ++vQueueCount;

        VkDeviceCreateInfo vDeviceInfo = {};
        vDeviceInfo.sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO;
        vDeviceInfo.pNext = NULL;
        vDeviceInfo.queueCreateInfoCount = vQueueCount;
        vDeviceInfo.pQueueCreateInfos = &vQueueInfos[0];
        vDeviceInfo.enabledLayerCount = mEnabledLayerNames.size();
        vDeviceInfo.ppEnabledLayerNames = vDeviceInfo.enabledLayerCount ? mEnabledLayerNames.data() : NULL;
        vDeviceInfo.enabledExtensionCount =  mExtensionNames.mDeviceExtensions.size();
        vDeviceInfo.ppEnabledExtensionNames = vDeviceInfo.enabledExtensionCount ? mExtensionNames.mDeviceExtensions.data() : NULL;
        vDeviceInfo.pEnabledFeatures = NULL;

        // enable all features
        VkPhysicalDeviceFeatures vFeatures;
        vkGetPhysicalDeviceFeatures(mGPUs[0], &vFeatures); //no multi adapter approach yet
        vDeviceInfo.pEnabledFeatures = &vFeatures;

        vResult = vkCreateDevice(mGPUs[0], &vDeviceInfo, NULL, &mRenderContext->mDevice);
        assert(vResult == VK_SUCCESS);

        InitQueues();//hard coded

        return vResult;
    }

    void InitQueues() //for testing purposes
    {
        vkGetDeviceQueue(mRenderContext->mDevice, mRenderContext->mTransferQueueFamily, 0, &mRenderContext->mTransferQueue);
		vkGetDeviceQueue(mRenderContext->mDevice, mRenderContext->mComputeQueueFamily, 0, &mRenderContext->mComputeQueue);
        vkGetDeviceQueue(mRenderContext->mDevice, mRenderContext->mGraphicsQueueFamily, 0, &mRenderContext->mGraphicsQueue);
        vkGetDeviceQueue(mRenderContext->mDevice, mGraphicsQueueFamilyIndex, 0, &mRenderContext->mPresentQueue);
        vkGetDeviceQueue(mRenderContext->mDevice, mSimulateQueueFamily, 0, &mSimulateQueue);
    }

	std::string GetApplicationName() const
    {
		return mApplicationName;
    }

    void InitCommandPool()
    {
        VkResult U_ASSERT_ONLY res;

        VkCommandBufferAllocateInfo vCommandBufferInfo = {};
        vCommandBufferInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
        vCommandBufferInfo.pNext = NULL;
        vCommandBufferInfo.commandPool = mCommandPool;
        vCommandBufferInfo.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
        vCommandBufferInfo.commandBufferCount = 1;

        res = vkAllocateCommandBuffers(mRenderContext->mDevice, &vCommandBufferInfo, &mCommandBuffer);
        assert(res == VK_SUCCESS);
    }

    void InitBackBuffer()
    {
        VkResult U_ASSERT_ONLY vResult;
        VkSemaphoreCreateInfo vSemaphoreInfo = {};
        vSemaphoreInfo.sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO;

        VkFenceCreateInfo vFenceInfo = {};
        vFenceInfo.sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO;
        vFenceInfo.flags = VK_FENCE_CREATE_SIGNALED_BIT;

        // BackBuffer is used to track which swapchain image and its associated
        // sync primitives are busy.  Having more BackBuffer's than swapchain
        // images may allows us to replace CPU wait on present_fence by GPU wait
        // on acquire_semaphore.
        const int count = mBackbufferCount;
        for (int i = 0; i < count; i++) {
            ArrakisBackbuffer vBuffer = {};
            vResult = vkCreateSemaphore(mRenderContext->mDevice, &vSemaphoreInfo, nullptr, &vBuffer.mAcquireSemaphore);
            assert(vResult == VK_SUCCESS);

            vResult = vkCreateSemaphore(mRenderContext->mDevice, &vSemaphoreInfo, nullptr, &vBuffer.mRenderSemaphore);
            assert(vResult == VK_SUCCESS);

			vResult = vkCreateSemaphore(mRenderContext->mDevice, &vSemaphoreInfo, nullptr, &vBuffer.mGuiRenderSemaphore);
			assert(vResult == VK_SUCCESS);

            vResult = vkCreateFence(mRenderContext->mDevice, &vFenceInfo, nullptr, &vBuffer.mPresentFence);
            assert(vResult == VK_SUCCESS);

            mRenderContext->mBackbuffers.push(vBuffer);
        }
    }

    void InitSwapchain()
    {

        std::vector<VkSurfaceFormatKHR> vFormats;

        uint32_t vFormatCount = 0;
        vkGetPhysicalDeviceSurfaceFormatsKHR(mGPUs[0], mSurface, &vFormatCount, nullptr);

        vFormats.resize(vFormatCount);
        vkGetPhysicalDeviceSurfaceFormatsKHR(mGPUs[0], mSurface, &vFormatCount, vFormats.data());

        mSurfaceFormat = vFormats[0];

        mRenderContext->mExtent.width = static_cast<uint32_t>(-1);
        mRenderContext->mExtent.height = static_cast<uint32_t>(-1);
        mRenderContext->mSwapchain = VK_NULL_HANDLE;
    }

    void AcquireBackBuffer()
    {
        VkResult U_ASSERT_ONLY vResult;

        // acquire just once when not presenting
        if (false && mRenderContext->mAcquiredBackbuffer.mAcquireSemaphore != VK_NULL_HANDLE){ //later it should be know that are we presenting or not
            return;
        }
            
        auto &vBuffer = mRenderContext->mBackbuffers.front();

        // wait until acquire and render semaphores are waited/unsignaled
        vResult = vkWaitForFences(mRenderContext->mDevice, 1, &vBuffer.mPresentFence, true, UINT64_MAX);
        assert(vResult == VK_SUCCESS);

        // reset the fence
        vResult = vkResetFences(mRenderContext->mDevice, 1, &vBuffer.mPresentFence);
        assert(vResult == VK_SUCCESS);

        vResult = vkAcquireNextImageKHR(mRenderContext->mDevice, mRenderContext->mSwapchain, UINT64_MAX, vBuffer.mAcquireSemaphore, VK_NULL_HANDLE, &vBuffer.mImageIndex);
        assert(vResult == VK_SUCCESS);

        mRenderContext->mAcquiredBackbuffer = vBuffer;
        mRenderContext->mBackbuffers.pop(); //what the hell just happened
    }

    void Present()
    {
        UpdateCamera(); //don't do this later

        VkResult U_ASSERT_ONLY vResult;
        
        const auto &vBuffer = mRenderContext->mAcquiredBackbuffer;

        VkPresentInfoKHR vPresentInfo = {};
        vPresentInfo.sType = VK_STRUCTURE_TYPE_PRESENT_INFO_KHR;
        vPresentInfo.waitSemaphoreCount = 1;
        vPresentInfo.pWaitSemaphores = &vBuffer.mGuiRenderSemaphore; //here it should be chosen
        vPresentInfo.swapchainCount = 1;
        vPresentInfo.pSwapchains = &mRenderContext->mSwapchain;
        vPresentInfo.pImageIndices = &vBuffer.mImageIndex;

        vResult = vkQueuePresentKHR(mRenderContext->mPresentQueue, &vPresentInfo);
        assert(vResult == VK_SUCCESS);

        vResult = vkQueueSubmit(mRenderContext->mPresentQueue, 0, nullptr, vBuffer.mPresentFence);
        assert(vResult == VK_SUCCESS);

        mRenderContext->mBackbuffers.push(vBuffer);        
    }

    void ResizeSwapchain(const uint32_t aWidth, const uint32_t aHeight)
    {

        VkResult U_ASSERT_ONLY vResult;

        VkSurfaceCapabilitiesKHR vCaps;
        vResult = vkGetPhysicalDeviceSurfaceCapabilitiesKHR(mGPUs[0], mSurface, &vCaps);
        assert(vResult == VK_SUCCESS);

        VkExtent2D vExtent = vCaps.currentExtent;

        if (vExtent.height == static_cast<uint32_t>(-1)){
            vExtent.width = aWidth;
            vExtent.height = aHeight;
        }
        
        if (vExtent.width < vCaps.minImageExtent.width){
            vExtent.width = vCaps.minImageExtent.width;
        }
        else if (vExtent.width > vCaps.maxImageExtent.width){
            vExtent.width = vCaps.maxImageExtent.width;
        }

        if (vExtent.height < vCaps.minImageExtent.height){
            vExtent.height = vCaps.minImageExtent.height;
        }
        else if (vExtent.width > vCaps.maxImageExtent.height){
            vExtent.height = vCaps.maxImageExtent.height;
        }
        
        if (mRenderContext->mExtent.width == vExtent.width && mRenderContext->mExtent.height == vExtent.height){
            return;
        }

        uint32_t vImageCount = 2; //should be mBackBufferCount
        
        if (vImageCount < vCaps.minImageCount){
            vImageCount = vCaps.minImageCount;
        }
        else if (vImageCount > vCaps.maxImageCount){
            vImageCount = vCaps.maxImageCount;
        }

        assert(vCaps.supportedUsageFlags & VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT);
        assert(vCaps.supportedTransforms & vCaps.currentTransform);
        assert(vCaps.supportedCompositeAlpha & (VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR |
											    VK_COMPOSITE_ALPHA_INHERIT_BIT_KHR));

        VkCompositeAlphaFlagBitsKHR vCompositeAlpha = (vCaps.supportedCompositeAlpha & VK_COMPOSITE_ALPHA_INHERIT_BIT_KHR) ?
                                                      VK_COMPOSITE_ALPHA_INHERIT_BIT_KHR : VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR;

        std::vector<VkPresentModeKHR> vModes;

        uint32_t vCount = 0;
        vResult = vkGetPhysicalDeviceSurfacePresentModesKHR(mGPUs[0], mSurface, &vCount, nullptr);
        assert(vResult == VK_SUCCESS);

        vModes.resize(vCount);
        vResult = vkGetPhysicalDeviceSurfacePresentModesKHR(mGPUs[0], mSurface, &vCount, vModes.data());
        assert(vResult == VK_SUCCESS);

        VkPresentModeKHR vModeFifo = VK_PRESENT_MODE_FIFO_KHR; //ugly rewrite
        for (auto vMode : vModes) {
            if ((true && vMode == VK_PRESENT_MODE_MAILBOX_KHR) ||
                (false && vMode == VK_PRESENT_MODE_IMMEDIATE_KHR)) {
                vModeFifo = vMode;
                break;
            }
        }

        VkSwapchainCreateInfoKHR vSwapchainInfo = {};
        vSwapchainInfo.sType = VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR;
        vSwapchainInfo.surface = mSurface;
        vSwapchainInfo.minImageCount = vImageCount;
        vSwapchainInfo.imageFormat = mSurfaceFormat.format;
        vSwapchainInfo.imageColorSpace = mSurfaceFormat.colorSpace;
        vSwapchainInfo.imageExtent = vExtent;
        vSwapchainInfo.imageArrayLayers = 1;
        vSwapchainInfo.imageUsage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT;

        std::vector<uint32_t> vQueueFamilies(1, mSimulateQueueFamily);

        if (mSimulateQueueFamily != mRenderContext->mPresentQueueFamily) {
            vQueueFamilies.push_back(mRenderContext->mPresentQueueFamily);

            vSwapchainInfo.imageSharingMode = VK_SHARING_MODE_CONCURRENT;
            vSwapchainInfo.queueFamilyIndexCount = static_cast<uint32_t>(vQueueFamilies.size());
            vSwapchainInfo.pQueueFamilyIndices = vQueueFamilies.data();
        }
        else {
            vSwapchainInfo.imageSharingMode = VK_SHARING_MODE_EXCLUSIVE;
        }

        vSwapchainInfo.preTransform = vCaps.currentTransform;;
        vSwapchainInfo.compositeAlpha = vCompositeAlpha;
        vSwapchainInfo.presentMode = vModeFifo;
        vSwapchainInfo.clipped = true;
        vSwapchainInfo.oldSwapchain = mRenderContext->mSwapchain;

        vResult = vkCreateSwapchainKHR(mRenderContext->mDevice, &vSwapchainInfo, nullptr, &mRenderContext->mSwapchain);
        assert(vResult == VK_SUCCESS);
    
        //setting up extent and viewport
        mRenderContext->mExtent = vExtent;

        VkViewport& vViewPort = mRenderContext->mViewPort;
        vViewPort.x = 0.0f;
        vViewPort.y = 0.0f;
        vViewPort.width = static_cast<float>(mRenderContext->mExtent.width);
        vViewPort.height = static_cast<float>(mRenderContext->mExtent.height);
        vViewPort.minDepth = 0.0f;
        vViewPort.maxDepth = 1.0f;

        VkRect2D& vScissors = mRenderContext->mScissors;
        vScissors.offset = { 0, 0 };
        vScissors.extent = mRenderContext->mExtent;
        //setting up extent and viewport

        // destroy the old swapchain
        if (vSwapchainInfo.oldSwapchain != VK_NULL_HANDLE) {
            vkDeviceWaitIdle(mRenderContext->mDevice);
            vkDestroySwapchainKHR(mRenderContext->mDevice, vSwapchainInfo.oldSwapchain, nullptr);
        }

        //attach new swapchain
    }

    /*static 

    static 

    static */

    void InitRenderPass()
    {
        VkResult U_ASSERT_ONLY vResult;

        VkAttachmentDescription vAttachment = {};
        vAttachment.format = mRenderContext->mFormat;
        vAttachment.samples = VK_SAMPLE_COUNT_1_BIT;
        vAttachment.loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR;
        vAttachment.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
        vAttachment.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
        vAttachment.finalLayout = VK_IMAGE_LAYOUT_PRESENT_SRC_KHR;

        VkAttachmentReference vAttachmentRef = {};
        vAttachmentRef.attachment = 0;
        vAttachmentRef.layout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;



        VkAttachmentDescription vDepthAttachment = {};
        vDepthAttachment.format = mRenderContext->FindDepthFormat();
        vDepthAttachment.samples = VK_SAMPLE_COUNT_1_BIT;
        vDepthAttachment.loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR;
        vDepthAttachment.storeOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;
        vDepthAttachment.stencilLoadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE;
        vDepthAttachment.stencilStoreOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;
        vDepthAttachment.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
        vDepthAttachment.finalLayout = VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL;

        VkAttachmentReference vDepthAttachmentRef = {};
        vDepthAttachmentRef.attachment = 1;
        vDepthAttachmentRef.layout = VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL;


        VkSubpassDescription vSubPass = {};
        vSubPass.pipelineBindPoint = VK_PIPELINE_BIND_POINT_GRAPHICS;
        vSubPass.colorAttachmentCount = 1;
        vSubPass.pColorAttachments = &vAttachmentRef;
        vSubPass.pDepthStencilAttachment = &vDepthAttachmentRef;

        std::array<VkSubpassDependency, 2> vSubPassDependencies;
        vSubPassDependencies[0].srcSubpass = VK_SUBPASS_EXTERNAL;
        vSubPassDependencies[0].dstSubpass = 0;
        vSubPassDependencies[0].srcStageMask = VK_PIPELINE_STAGE_BOTTOM_OF_PIPE_BIT;
        vSubPassDependencies[0].dstStageMask = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;
        vSubPassDependencies[0].srcAccessMask = VK_ACCESS_MEMORY_READ_BIT;
        vSubPassDependencies[0].dstAccessMask = VK_ACCESS_COLOR_ATTACHMENT_READ_BIT |
                                                VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT;
        vSubPassDependencies[0].dependencyFlags = VK_DEPENDENCY_BY_REGION_BIT;

        vSubPassDependencies[1].srcSubpass = 0;
        vSubPassDependencies[1].dstSubpass = VK_SUBPASS_EXTERNAL;
        vSubPassDependencies[1].srcStageMask = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;
        vSubPassDependencies[1].dstStageMask = VK_PIPELINE_STAGE_BOTTOM_OF_PIPE_BIT;
        vSubPassDependencies[1].srcAccessMask = VK_ACCESS_COLOR_ATTACHMENT_READ_BIT |
            VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT;
        vSubPassDependencies[1].dstAccessMask = VK_ACCESS_MEMORY_READ_BIT;
        vSubPassDependencies[1].dependencyFlags = VK_DEPENDENCY_BY_REGION_BIT;

        std::array<VkAttachmentDescription, 2> vAttachments = {vAttachment, vDepthAttachment};
        VkRenderPassCreateInfo vRenderPassInfo = {};
        vRenderPassInfo.sType = VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO;
        vRenderPassInfo.attachmentCount = vAttachments.size();
        vRenderPassInfo.pAttachments = vAttachments.data();
        vRenderPassInfo.subpassCount = 1;
        vRenderPassInfo.pSubpasses = &vSubPass;
        vRenderPassInfo.dependencyCount = static_cast<uint32_t>(vSubPassDependencies.size());
        vRenderPassInfo.pDependencies = vSubPassDependencies.data();

        vResult = vkCreateRenderPass(mRenderContext->mDevice, &vRenderPassInfo, nullptr, &mRenderContext->mRenderPass);
        assert(vResult == VK_SUCCESS);
    }

    void InitShaders()
    {

    }

    void InitDescriptorSetLayout()
    {
        if (mUsePushConstants) {
            return;
        }

        VkResult U_ASSERT_ONLY vResult;
            
        VkDescriptorSetLayoutBinding vLayoutBindings = {};
        vLayoutBindings.binding = 0;
        vLayoutBindings.descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER_DYNAMIC;
        vLayoutBindings.descriptorCount = 1;
        vLayoutBindings.stageFlags = VK_SHADER_STAGE_FRAGMENT_BIT | VK_SHADER_STAGE_VERTEX_BIT;

        VkDescriptorSetLayoutBinding vLayoutBindings_InnerVolume = {};
        vLayoutBindings_InnerVolume.binding = 1;
        vLayoutBindings_InnerVolume.descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER_DYNAMIC;
        vLayoutBindings_InnerVolume.descriptorCount = 1;
        vLayoutBindings_InnerVolume.stageFlags = VK_SHADER_STAGE_FRAGMENT_BIT;

        VkDescriptorSetLayoutBinding vLayoutBindings_LeafVolume = {};
        vLayoutBindings_LeafVolume.binding = 2;
        vLayoutBindings_LeafVolume.descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER_DYNAMIC;
        vLayoutBindings_LeafVolume.descriptorCount = 1;
        vLayoutBindings_LeafVolume.stageFlags = VK_SHADER_STAGE_FRAGMENT_BIT;

        VkDescriptorSetLayoutBinding vLayoutBindings_Light = {};
        vLayoutBindings_Light.binding = 3;
        vLayoutBindings_Light.descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER_DYNAMIC;
        vLayoutBindings_Light.descriptorCount = 1;
        vLayoutBindings_Light.stageFlags = VK_SHADER_STAGE_FRAGMENT_BIT;

        VkDescriptorSetLayoutBinding vLayoutBindings_Photonmap = {};
        vLayoutBindings_Photonmap.binding = 4;
        vLayoutBindings_Photonmap.descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER_DYNAMIC;
        vLayoutBindings_Photonmap.descriptorCount = 1;
        vLayoutBindings_Photonmap.stageFlags = VK_SHADER_STAGE_FRAGMENT_BIT;

        VkDescriptorSetLayoutBinding vLayoutBindings_Materials = {};
        vLayoutBindings_Materials.binding = 5;
        vLayoutBindings_Materials.descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER_DYNAMIC;
        vLayoutBindings_Materials.descriptorCount = 1;
        vLayoutBindings_Materials.stageFlags = VK_SHADER_STAGE_FRAGMENT_BIT;

        VkDescriptorSetLayoutBinding vLayoutBindings_cache = {};
        vLayoutBindings_cache.binding = 6;
        vLayoutBindings_cache.descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER_DYNAMIC;
        vLayoutBindings_cache.descriptorCount = 1;
        vLayoutBindings_cache.stageFlags = VK_SHADER_STAGE_FRAGMENT_BIT;

        std::array<VkDescriptorSetLayoutBinding, 7> bidings = {vLayoutBindings, vLayoutBindings_InnerVolume, vLayoutBindings_LeafVolume, vLayoutBindings_Light, vLayoutBindings_Photonmap, vLayoutBindings_Materials, vLayoutBindings_cache};

        VkDescriptorSetLayoutCreateInfo vLayoutInfo = {};
        vLayoutInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO;
        vLayoutInfo.bindingCount = bidings.size();
        vLayoutInfo.pBindings = bidings.data();

        vResult = vkCreateDescriptorSetLayout(mRenderContext->mDevice, &vLayoutInfo, nullptr, &mRenderContext->mDescSetLayout);
        assert(vResult == VK_SUCCESS);				
    }

    void InitPipelineLayout() //bounded with InitPipeline
    {
        VkResult U_ASSERT_ONLY vResult;

        VkPushConstantRange vPushConstantRange = {};

        VkPipelineLayoutCreateInfo vPipelineLayoutInfo = {};
        vPipelineLayoutInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;

        if (mUsePushConstants) {
            vPushConstantRange.stageFlags = VK_SHADER_STAGE_FRAGMENT_BIT;
            vPushConstantRange.offset = 0;
            vPushConstantRange.size = 16; // sizeof(ShaderParamBlock); ERROR NOT CORRECT VALUE  

            vPipelineLayoutInfo.pushConstantRangeCount = 1;
            vPipelineLayoutInfo.pPushConstantRanges = &vPushConstantRange;
        }
        else {
            vPipelineLayoutInfo.setLayoutCount = 1;
            vPipelineLayoutInfo.pSetLayouts = &mRenderContext->mDescSetLayout;
        }

        vResult = vkCreatePipelineLayout(mRenderContext->mDevice, &vPipelineLayoutInfo, nullptr, &mRenderContext->mPipelineLayout);
        assert(vResult == VK_SUCCESS);
    }

    void InitPipeline(ArrakisRenderingPrimitiveVulkan& aRenderingPrimitive)
    {
        VkResult U_ASSERT_ONLY vResult;

        VkPipelineViewportStateCreateInfo vViewportInfo= {};
        vViewportInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO;
        // both dynamic
        vViewportInfo.viewportCount = 1;
        vViewportInfo.scissorCount = 1;

        VkPipelineRasterizationStateCreateInfo vRasterInfo = {};
        vRasterInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO;
        vRasterInfo.depthClampEnable = false;
        vRasterInfo.rasterizerDiscardEnable = false;
        vRasterInfo.polygonMode = VK_POLYGON_MODE_FILL;
        vRasterInfo.cullMode = VK_CULL_MODE_BACK_BIT;
        vRasterInfo.frontFace = VK_FRONT_FACE_COUNTER_CLOCKWISE;
        vRasterInfo.depthBiasEnable = false;
        vRasterInfo.lineWidth = 1.0f;

        VkPipelineMultisampleStateCreateInfo vMultisampleInfo = {};
        vMultisampleInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO;
        vMultisampleInfo.rasterizationSamples = VK_SAMPLE_COUNT_1_BIT;
        vMultisampleInfo.sampleShadingEnable = false;
        vMultisampleInfo.pSampleMask = nullptr;
        vMultisampleInfo.alphaToCoverageEnable = false;
        vMultisampleInfo.alphaToOneEnable = false;

        VkPipelineColorBlendAttachmentState vBlendAttachment = {};
        vBlendAttachment.blendEnable = true;
        vBlendAttachment.srcColorBlendFactor = VK_BLEND_FACTOR_SRC_ALPHA;
        vBlendAttachment.dstColorBlendFactor = VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;
        vBlendAttachment.colorBlendOp = VK_BLEND_OP_ADD;
        vBlendAttachment.srcAlphaBlendFactor = VK_BLEND_FACTOR_ONE;
        vBlendAttachment.dstAlphaBlendFactor = VK_BLEND_FACTOR_ZERO;
        vBlendAttachment.alphaBlendOp = VK_BLEND_OP_ADD;
        vBlendAttachment.colorWriteMask = VK_COLOR_COMPONENT_R_BIT |
                                          VK_COLOR_COMPONENT_G_BIT |
                                          VK_COLOR_COMPONENT_B_BIT |
                                          VK_COLOR_COMPONENT_A_BIT;

        VkPipelineColorBlendStateCreateInfo vBlendingInfo = {};
        vBlendingInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO;
        vBlendingInfo.logicOpEnable = false;
        vBlendingInfo.attachmentCount = 1;
        vBlendingInfo.pAttachments = &vBlendAttachment;

        std::array<VkDynamicState, 2> vDynamicStates = { VK_DYNAMIC_STATE_VIEWPORT, VK_DYNAMIC_STATE_SCISSOR };

        struct VkPipelineDynamicStateCreateInfo vDynamicInfo = {};
        vDynamicInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO;
        vDynamicInfo.dynamicStateCount = static_cast<uint32_t>(vDynamicStates.size());
        vDynamicInfo.pDynamicStates = vDynamicStates.data();

		std::array< VkPipelineShaderStageCreateInfo, 2 > vShaderStages;

		std::string vVertShaderSourceDst = "D:/Arrakis/Arrakis/Shaders/basic_raycaster.vert";//hard code for now       
		mShaderManager->Compile(vVertShaderSourceDst, vShaderStages[0], mRenderContext->mDevice);

		std::string vFragShaderSourceDst = "D:/Arrakis/Arrakis/Shaders/basic_raycaster.frag";
		mShaderManager->Compile(vFragShaderSourceDst, vShaderStages[1], mRenderContext->mDevice);


        VkPipelineDepthStencilStateCreateInfo vDepthStencil = {};
        vDepthStencil.sType = VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO;
        vDepthStencil.depthTestEnable = VK_TRUE;
        vDepthStencil.depthWriteEnable = VK_TRUE;
        vDepthStencil.depthCompareOp = VK_COMPARE_OP_LESS;
        vDepthStencil.depthBoundsTestEnable = VK_FALSE;
        vDepthStencil.stencilTestEnable = VK_FALSE;

        VkGraphicsPipelineCreateInfo vPipelineInfo = {};
        vPipelineInfo.sType = VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO;
        vPipelineInfo.stageCount = 2; 
        vPipelineInfo.pStages = vShaderStages.data();
        vPipelineInfo.pVertexInputState = &aRenderingPrimitive.GetVertexInputState();
        vPipelineInfo.pInputAssemblyState = &aRenderingPrimitive.GetInputAssemblyState();
        vPipelineInfo.pTessellationState = nullptr;
        vPipelineInfo.pViewportState = &vViewportInfo;
        vPipelineInfo.pRasterizationState = &vRasterInfo;
        vPipelineInfo.pMultisampleState = &vMultisampleInfo;
        vPipelineInfo.pDepthStencilState = &vDepthStencil;
        vPipelineInfo.pColorBlendState = &vBlendingInfo;
        vPipelineInfo.pDynamicState = &vDynamicInfo;
        vPipelineInfo.layout = mRenderContext->mPipelineLayout;
        vPipelineInfo.renderPass = mRenderContext->mRenderPass;
        vPipelineInfo.subpass = 0;

        vResult = vkCreateGraphicsPipelines(mRenderContext->mDevice, VK_NULL_HANDLE, 1, &vPipelineInfo, nullptr, &mRenderContext->mPipeline);
        assert(vResult == VK_SUCCESS);
    }

    void HandleKey(ArrakisInput::Key aKey)
    {        
        ArrakisCamera& vCamera = ArrakisCamera::GetInstance();
        ArrakisInputHandler::MoveCamera(vCamera, aKey);
        UpdateCamera();
    }

    void HandleMouse(ArrakisInput::Mouse aMouse, int32_t aPosX, int32_t aPosY)
    {
        ArrakisCamera& vCamera = ArrakisCamera::GetInstance();
        ArrakisInputHandler::MoveCamera(vCamera, aMouse, aPosX, aPosY, mMousePos);

        mMousePos = glm::vec2(static_cast<float>(aPosX), static_cast<float>(aPosY));//needed
        UpdateCamera();
    }

    void HandleMouse(ArrakisInput::Mouse aMouse, const short aWheelDelta)
    {
        ArrakisCamera& vCamera = ArrakisCamera::GetInstance();
        ArrakisInputHandler::MoveCamera(vCamera, aMouse, aWheelDelta);
        UpdateCamera();
        UpdateObjects();
    }

    void UpdateObjects()
    {
        
    }

    void SetMousePos(float aMousePosX, float aMousePosY)
    {
        mMousePos = glm::vec2(aMousePosX, aMousePosY);
    }
 
    void GetSwapChainImages(ArrakisRenderImagesVulkan& aRenderImages) const
    {
        VkResult U_ASSERT_ONLY vResult;
        uint32_t vCount = 0;

        vResult = vkGetSwapchainImagesKHR(mRenderContext->mDevice, mRenderContext->mSwapchain, &vCount, nullptr);
        assert(vResult == VK_SUCCESS);

        aRenderImages.mImages.resize(vCount);

        vResult = vkGetSwapchainImagesKHR(mRenderContext->mDevice, mRenderContext->mSwapchain, &vCount, aRenderImages.mImages.data());
        assert(vResult == VK_SUCCESS);
    }

    
private:
	 
    VkResult InitGlobalExtensionProperties(tLayerProperties& aLayerProperties)
    {
        VkExtensionProperties* vInstanceExtensions;
        uint32_t vInstanceExtensionCount;
        VkResult vResult;

        char* vLayerName = NULL;

        vLayerName = aLayerProperties.mProperties.layerName;

        do {
            vResult = vkEnumerateInstanceExtensionProperties(vLayerName, &vInstanceExtensionCount, NULL);

            if (vResult){
                return vResult;
            }
                
            if (vInstanceExtensionCount == 0) {
                return VK_SUCCESS;
            }

            aLayerProperties.mExtensions.resize(vInstanceExtensionCount);
            vInstanceExtensions = aLayerProperties.mExtensions.data(); //range check
            vResult = vkEnumerateInstanceExtensionProperties(vLayerName, &vInstanceExtensionCount, vInstanceExtensions);

        } while (vResult == VK_INCOMPLETE);

        return vResult;
    }

    void InitInstanceExtensionNames()//check me
    {   
        mExtensionNames.mInstanceExtensions.push_back(VK_KHR_SURFACE_EXTENSION_NAME);
#ifdef _WIN32
        mExtensionNames.mInstanceExtensions.push_back(VK_KHR_WIN32_SURFACE_EXTENSION_NAME);
#else
        info.instance_extension_names.push_back(VK_KHR_XCB_SURFACE_EXTENSION_NAME);
#endif
        InitInstanceExtensionNamesDebug();
    }

    void InitInstanceExtensionNamesDebug()
    {
#ifdef U_ASSERT_ONLY
        mExtensionNames.mInstanceExtensions.push_back("VK_EXT_debug_report");
#else

#endif
    }

    void InitDeviceExtensionNames()//check me
    {
        mExtensionNames.mDeviceExtensions.push_back(VK_KHR_SWAPCHAIN_EXTENSION_NAME);
    }

    void UpdateCamera() const
    { 
        ArrakisCamera& vCamera = ArrakisCamera::GetInstance();

        const glm::mat4 vView = glm::lookAt(vCamera.mEyePos, vCamera.mCenter, vCamera.mUp);

        float aspect = static_cast<float>(mRenderContext->mExtent.width) / static_cast<float>(mRenderContext->mExtent.height);
        const glm::mat4 projection = glm::perspective(0.4f, aspect, 0.1f, 256.0f);

        // Vulkan clip space has inverted Y and half Z.
        const glm::mat4 clip(1.0f, 0.0f, 0.0f, 0.0f,
                             0.0f, -1.0f, 0.0f, 0.0f,
                             0.0f, 0.0f, 0.5f, 0.5f,
                             0.0f, 0.0f, 0.0f, 1.0f);

        
        vCamera.mViewProjection = clip * projection * vView;

        //glm::vec4 test(0,0,0,1);
        //glm::vec4 test2 = glm::vec4(vCamera.mEyePos,1) * vCamera.mViewProjection;
        //test = test*glm::inverse(vCamera.mViewProjection);
    }

    std::string mApplicationName;

    tInstanceLayerProperties mInstanceLayerProperties;
    tExtensionNames mExtensionNames;
    tInstance mInstance;

    VkSurfaceKHR mSurface;
    VkSurfaceFormatKHR mSurfaceFormat;

    std::vector<const char*> mEnabledLayerNames;

    std::vector<VkPhysicalDevice> mGPUs;

    std::vector<VkQueueFamilyProperties> mQueueProperties;
    uint32_t mQueueCount;
    uint32_t mGraphicsQueueFamilyIndex;

    VkPhysicalDeviceMemoryProperties mMemoryProperties;


    VkCommandPool mCommandPool;
    VkCommandBuffer mCommandBuffer; //hmmm

    uint32_t mBackbufferCount;    
    
    //ctx
    uint32_t mSimulateQueueFamily;
    VkQueue mSimulateQueue;
    //ctx

    ArrakisShaderManagerVulkan::tPtr mShaderManager;

    bool mUsePushConstants;
    bool mSimulationPaused;

    ArrakisRenderContextVulkan::tPtr mRenderContext;

    glm::vec2 mMousePos;//ove it out from here

	const bool mComputeEnabled = true;
    const bool mTransferQueueEnabled = true;
};
