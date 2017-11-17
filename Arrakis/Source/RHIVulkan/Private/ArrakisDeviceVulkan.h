#pragma once
#include <vulkan/vulkan.h> //Erase later it is just a placeholder to get rid of IDE warnings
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

#ifdef VULKAN_DEVICE_GROUP_ENABLED
    void CreateDeviceGroup(const VkInstance& aInstance);
#endif

    void GetDeviceExtensions(std::vector<std::string> aDeviceExtensions, std::vector<std::string> aDeviceLayers, bool& aDebugMarkers);

private:

    VkDevice mDevice;
    VkPhysicalDevice mPhysDevice;
    VkPhysicalDeviceProperties mPhysDeviceProps;
    VkPhysicalDeviceFeatures mPhysDeviceFeatures;

    std::vector<VkQueueFamilyProperties> mQueueProps;

    ArrakisQueueVulkan* mQueue;
    const bool mIsDeviceGroup = false;

};