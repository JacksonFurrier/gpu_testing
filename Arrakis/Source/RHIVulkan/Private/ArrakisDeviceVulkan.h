#pragma once

#include "ArrakisRHIVulkanPrivate.h"
#include "ArrakisConfigurationVulkan.h"
#include <vector>

class ArrakisQueueVulkan;
class ArrakisDeviceVulkan
{
public:

    ArrakisDeviceVulkan(VkPhysicalDevice aDevice);
    ArrakisDeviceVulkan(bool aHasMultiAdapter);
        
    ~ArrakisDeviceVulkan();

    void InitDevice();
    void CreateDevice();
    const VkDevice GetDevice() const;

#ifdef VULKAN_DEVICE_GROUP_ENABLED
    void CreateDeviceGroup(const VkInstance& aInstance);
#endif

    void GetDeviceExtensions(std::vector<const char*> aDeviceExtensions,
                             std::vector<const char*> aDeviceLayers, bool& aDebugMarkers);

private:

    VkDevice mDevice;
    VkPhysicalDevice mPhysDevice;
    VkPhysicalDeviceProperties mPhysDeviceProps;
    VkPhysicalDeviceFeatures mPhysDeviceFeatures;

    std::vector<VkQueueFamilyProperties> mQueueProps;

    ArrakisQueueVulkan* mQueue;
    const bool mIsDeviceGroup = false;

};