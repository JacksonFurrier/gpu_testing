#include "RHIVulkan/Private/ArrakisDeviceVulkan.h"
#include <assert.h>

ArrakisDeviceVulkan::ArrakisDeviceVulkan(VkPhysicalDevice aDevice)
  : mPhysDevice(aDevice), mDevice(VK_NULL_HANDLE) {
}

ArrakisDeviceVulkan::ArrakisDeviceVulkan(bool aHasMultiAdapter)
  : mPhysDevice(VK_NULL_HANDLE), mDevice(VK_NULL_HANDLE), mIsDeviceGroup(aHasMultiAdapter) {
}

ArrakisDeviceVulkan::~ArrakisDeviceVulkan() {
    if (mDevice != VK_NULL_HANDLE) {
        //implement cleanup function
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

    uint32_t vQueueCount = 0;
    vkGetPhysicalDeviceQueueFamilyProperties(mPhysDevice, &vQueueCount, nullptr);
    assert(vQueueCount >= 1);

    mQueueProps.resize(vQueueCount);
    vkGetPhysicalDeviceQueueFamilyProperties(mPhysDevice, &vQueueCount, mQueueProps.data());

    int32_t vGraphicsQueueFamily = -1;
    int32_t vComputeQueueFamily = -1;
    int32_t vTransferQueueFamily = -1;

    for (uint32_t vIndex = 0; vIndex < vQueueCount; vIndex++) {
        const VkQueueFamilyProperties& vQueue = mQueueProps[vIndex];

        bool vIsGraphicsQueue = vQueue.queueFlags & VK_QUEUE_GRAPHICS_BIT;
        bool vIsComputeQueue = vQueue.queueFlags & VK_QUEUE_COMPUTE_BIT;
        bool vIsTransferQueue = vQueue.queueFlags & VK_QUEUE_TRANSFER_BIT;

        if (vGraphicsQueueFamily < 0
            && ((vQueue.queueFlags & VK_QUEUE_GRAPHICS_BIT) == VK_QUEUE_GRAPHICS_BIT)) {
            vGraphicsQueueFamily = vIndex;
        }

        if (vComputeQueueFamily < 0
            && ((vQueue.queueFlags & VK_QUEUE_COMPUTE_BIT) == VK_QUEUE_COMPUTE_BIT)
            && !vIsGraphicsQueue) {
            vComputeQueueFamily = vIndex;
        }

        if (vTransferQueueFamily < 0
            && ((vQueue.queueFlags & VK_QUEUE_TRANSFER_BIT) == VK_QUEUE_TRANSFER_BIT)
            && !vIsGraphicsQueue) {
            vTransferQueueFamily = vIndex;
        }
    }

    //SET ME LATER
    std::array<float, 3> vQueuePriorities = {0.0, 1.0f, 1.0f};
    std::array<VkDeviceQueueCreateInfo, 3> vQueueInfos = {};

    const uint8_t vGraphics = QueueIndex::Graphics;
    const uint8_t vCompute = QueueIndex::Compute;
    const uint8_t vTransfer = QueueIndex::Transfer;

    vQueueInfos[vGraphics].sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO;
    vQueueInfos[vGraphics].pNext = nullptr;
    vQueueInfos[vGraphics].queueCount = 1;
    vQueueInfos[vGraphics].pQueuePriorities = &vQueuePriorities[0];
    vQueueInfos[vGraphics].queueFamilyIndex = vGraphicsQueueFamily;

    vQueueInfos[vCompute].sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO;
    vQueueInfos[vCompute].pNext = nullptr;
    vQueueInfos[vCompute].queueCount = 1;
    vQueueInfos[vCompute].pQueuePriorities = &vQueuePriorities[1];
    vQueueInfos[vCompute].queueFamilyIndex = vComputeQueueFamily;

    vQueueInfos[vTransfer].sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO;
    vQueueInfos[vTransfer].pNext = nullptr;
    vQueueInfos[vTransfer].queueCount = 1;
    vQueueInfos[vTransfer].pQueuePriorities = &vQueuePriorities[2];
    vQueueInfos[vTransfer].queueFamilyIndex = vTransferQueueFamily;

    mQueueFamily = {vGraphicsQueueFamily, vComputeQueueFamily, vTransferQueueFamily};

    vDeviceCreateInfo.queueCreateInfoCount = static_cast<uint32_t>(vQueueInfos.size());
    if (vComputeQueueFamily == vTransferQueueFamily)
        vDeviceCreateInfo.queueCreateInfoCount = 2;  //TODO temporary solution
    vDeviceCreateInfo.pQueueCreateInfos = &vQueueInfos[0];

    vResult = vkCreateDevice(mPhysDevice, &vDeviceCreateInfo, nullptr, &mDevice);
    assert(vResult == VK_SUCCESS);

    vkGetPhysicalDeviceMemoryProperties(mPhysDevice, &mMemProperties);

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