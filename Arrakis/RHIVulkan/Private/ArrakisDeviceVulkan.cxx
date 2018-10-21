#include "RHIVulkan/Private/ArrakisDeviceVulkan.h"

#include <assert.h>

#include "RHI/Public/ArrakisGPUAllocator.h"
#include "RHIVulkan/Public/ArrakisGPUAllocatorVulkan.h"
#include "RHIVulkan/Public/ArrakisQueueManagerVulkan.h"

ArrakisDeviceVulkan::ArrakisDeviceVulkan(VkPhysicalDevice aDevice)
  : mPhysDevice(aDevice), mDevice(VK_NULL_HANDLE) {
}

ArrakisDeviceVulkan::ArrakisDeviceVulkan(bool aHasMultiAdapter)
  : mPhysDevice(VK_NULL_HANDLE), mDevice(VK_NULL_HANDLE), mIsDeviceGroup(aHasMultiAdapter) {
}

ArrakisDeviceVulkan::~ArrakisDeviceVulkan() {
    if (mDevice != VK_NULL_HANDLE) {
        //TODO
        // vkDestroyDevice(mDevice, nullptr);
        mDevice = VK_NULL_HANDLE;
    }
}

#ifdef VULKAN_DEVICE_GROUP_ENABLED
void ArrakisDeviceVulkan::CreateDeviceGroup(const VkInstance& aInstance) {
    if (mIsDeviceGroup) {
        VkResult vResult;

        VkDeviceCreateInfo vDeviceCreateInfo = {VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO};

        uint32_t vDeviceGroupCount = 0;
        VkPhysicalDeviceGroupProperties* vProps = nullptr;

        vResult = vkEnumeratePhysicalDeviceGroups(aInstance, &vDeviceGroupCount, nullptr);
        assert(vResult >= VK_SUCCESS);

        vProps = new VkPhysicalDeviceGroupProperties[vDeviceGroupCount
                                                     * sizeof(VkPhysicalDeviceGroupProperties)];

        for (uint32_t i = 0; i < vDeviceGroupCount; ++i) {
            vProps[i].sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_GROUP_PROPERTIES;
            vProps[i].pNext = nullptr;
        }

        vResult = vkEnumeratePhysicalDeviceGroups(aInstance, &vDeviceGroupCount, vProps);
        assert(vResult >= VK_SUCCESS);

        // If the first device group has more than one physical device. create
        // a logical device using all of the physical devices.
        VkDeviceGroupDeviceCreateInfo vDeviceGroupInfo = {
          VK_STRUCTURE_TYPE_DEVICE_GROUP_DEVICE_CREATE_INFO};
        if (vProps[0].physicalDeviceCount > 1) {
            vDeviceGroupInfo.physicalDeviceCount = vProps[0].physicalDeviceCount;
            vDeviceGroupInfo.pPhysicalDevices = vProps[0].physicalDevices;
            vDeviceCreateInfo.pNext = &vDeviceGroupInfo;
        }

        vkCreateDevice(vProps[0].physicalDevices[0], &vDeviceCreateInfo, nullptr, &mDevice);

        delete[] vProps;
    }
    else {
        //log bad usage
        return;
    }
}
#endif

void ArrakisDeviceVulkan::CreateDevice() {
    assert(mDevice == VK_NULL_HANDLE);

    VkResult vResult;

    VkDeviceCreateInfo vDeviceCreateInfo = {VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO};

    std::vector<const char*> vDeviceExtensions;
    std::vector<const char*> vValidationLayers;

    bool vIsDebugMarkerSupported = false;
    GetDeviceExtensions(vDeviceExtensions, vValidationLayers, vIsDebugMarkerSupported);

    vDeviceCreateInfo.enabledExtensionCount = vDeviceExtensions.size();
    vDeviceCreateInfo.ppEnabledExtensionNames = vDeviceExtensions.data();

    vDeviceCreateInfo.enabledLayerCount = vValidationLayers.size();
    vDeviceCreateInfo.ppEnabledLayerNames =
      (vDeviceCreateInfo.enabledLayerCount > 0) ? vValidationLayers.data() : nullptr;

    uint32_t vQueueFamilyCount = 0;
    vkGetPhysicalDeviceQueueFamilyProperties(mPhysDevice, &vQueueFamilyCount, nullptr);
    assert(vQueueFamilyCount >= 1);

    mQueueProps.resize(vQueueFamilyCount);
    vkGetPhysicalDeviceQueueFamilyProperties(mPhysDevice, &vQueueFamilyCount, mQueueProps.data());

    vkGetPhysicalDeviceFeatures(mPhysDevice, &mPhysDeviceFeatures);

    /*int32_t vGraphicsQueueFamily = -1;
    int32_t vComputeQueueFamily = -1;
    int32_t vTransferQueueFamily = -1;*/

    mQueueManager = makeUnique<ArrakisQueueManagerVulkan>();

    //std::vector<float> vQueuePriorities(vQueueFamilyCount);
    std::vector<VkDeviceQueueCreateInfo> vQueueInfos(vQueueFamilyCount);
    std::vector<std::unique_ptr<std::vector<float>>> vPriorities;

    ArrakisQueueManager::QueueProperties vPropertiesAll = 0;

    for (uint32_t vIndex = 0; vIndex < vQueueFamilyCount; vIndex++) {
        const VkQueueFamilyProperties& vQueue = mQueueProps[vIndex];

        bool vIsGraphicsQueue = vQueue.queueFlags & VK_QUEUE_GRAPHICS_BIT;
        bool vIsComputeQueue = vQueue.queueFlags & VK_QUEUE_COMPUTE_BIT;
        bool vIsTransferQueue = vQueue.queueFlags & VK_QUEUE_TRANSFER_BIT;
        ArrakisQueueManager::QueueProperties vProperties =
          (vIsGraphicsQueue ? ArrakisQueueManager::GRAPHICS_BIT : 0)
          | (vIsComputeQueue ? ArrakisQueueManager::COMPUTE_BIT : 0)
          | (vIsTransferQueue ? ArrakisQueueManager::TRANSFER_BIT : 0);

        vPropertiesAll |= vProperties;

        ArrakisQueueManager::QueueFamilyData vQueueFamilyData;
        vQueueFamilyData.mProps = vProperties;
        //this could be set based on the last execution
        vQueueFamilyData.mNumHighPriorityQueues = 2;
        vQueueFamilyData.mNumLowPriorityQueues = 2;

        mQueueManager->AddQueueFamily(vQueueFamilyData, vQueue.queueCount, vIndex);

        vPriorities.push_back(std::make_unique<std::vector<float>>(vQueue.queueCount, 1.f));

        vQueueInfos[vIndex].sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO;
        vQueueInfos[vIndex].pNext = nullptr;
        vQueueInfos[vIndex].queueCount = vQueue.queueCount;
        vQueueInfos[vIndex].pQueuePriorities = vPriorities.back()->data();
        vQueueInfos[vIndex].queueFamilyIndex = vIndex;
    }
    assert((vPropertiesAll & ArrakisQueueManager::GRAPHICS_BIT)
           && (vPropertiesAll & ArrakisQueueManager::COMPUTE_BIT)
           && (vPropertiesAll & ArrakisQueueManager::TRANSFER_BIT));

    vDeviceCreateInfo.queueCreateInfoCount = static_cast<uint32_t>(vQueueInfos.size());
    vDeviceCreateInfo.pQueueCreateInfos = vQueueInfos.data();

    vResult = vkCreateDevice(mPhysDevice, &vDeviceCreateInfo, nullptr, &mDevice);
    assert(vResult == VK_SUCCESS);

    mQueueManager->QueryQueues(mDevice);

    vkGetPhysicalDeviceMemoryProperties(mPhysDevice, &mMemProperties);

    mAllocator = makeUnique<ArrakisGPUAllocatorVulkan>(this);  //create new allocator PROTO

#if VULKAN_HAS_DRAW_MARKERS_ENABLED

#endif
}

const VkDevice ArrakisDeviceVulkan::GetDevice() const  //inline him for opt.
{
    if (mDevice != VK_NULL_HANDLE)
        return mDevice;
    else
        return nullptr;
}

VkFormat ArrakisDeviceVulkan::FindSupportedFormat(const std::vector<VkFormat>& aCandidates,
                                                  VkImageTiling aTiling,
                                                  VkFormatFeatureFlags aFeatures) const {
    for (VkFormat format : aCandidates) {
        VkFormatProperties aProps;
        vkGetPhysicalDeviceFormatProperties(mPhysDevice, format, &aProps);
        if (aTiling == VK_IMAGE_TILING_LINEAR
            && (aProps.linearTilingFeatures & aFeatures) == aFeatures) {
            return format;
        }
        else if (aTiling == VK_IMAGE_TILING_OPTIMAL
                 && (aProps.optimalTilingFeatures & aFeatures) == aFeatures) {
            return format;
        }
    }
    //std::cerr << "Could not find suitable format" << std::endl;
    assert(false);
}

uint32_t ArrakisDeviceVulkan::FindMemoryType(uint32_t aTypeFilter,
                                             VkMemoryPropertyFlags aProperties) const {
    VkPhysicalDeviceMemoryProperties memProperties;
    vkGetPhysicalDeviceMemoryProperties(mPhysDevice, &memProperties);
    for (uint32_t i = 0; i < memProperties.memoryTypeCount; i++) {
        if ((aTypeFilter & (1 << i))
            && (memProperties.memoryTypes[i].propertyFlags & aProperties) == aProperties) {
            return i;
        }
    }
    //std::cerr << "Could not find memory type" << std::endl;
    assert(false);
}

uint32_t ArrakisDeviceVulkan::Allocate(uint32_t aMemoryType, uint32_t aSize, uint32_t aAlignment,
                                       uint32_t aProperties) {
    return mAllocator->Allocate(aMemoryType, aSize, aAlignment, aProperties);
}