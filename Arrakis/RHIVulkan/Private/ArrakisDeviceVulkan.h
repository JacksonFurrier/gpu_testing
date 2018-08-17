#pragma once

#include <array>
#include <vector>

#include "RHIVulkan/Private/ArrakisRHIVulkanPrivate.h"
#include "RHIVulkan/Public/ArrakisConfigurationVulkan.h"

enum QueueIndex : uint8_t
{
    Graphics = 0,
    Compute = 1,
    Transfer = 2
};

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

    void GetDeviceExtensions(std::vector<const char*>& aDeviceExtensions,
                             std::vector<const char*>& aDeviceLayers, bool& aDebugMarkers);

    const VkPhysicalDeviceMemoryProperties& getMemProperties() const { return mMemProperties; }

  private:
    VkDevice mDevice;
    VkPhysicalDevice mPhysDevice;
    VkPhysicalDeviceProperties mPhysDeviceProps;
    VkPhysicalDeviceFeatures mPhysDeviceFeatures;
    VkPhysicalDeviceMemoryProperties mMemProperties;

    std::vector<VkQueueFamilyProperties> mQueueProps;
    std::array<uint32_t, 3> mQueueFamily;

    ArrakisQueueVulkan* mQueue;
    const bool mIsDeviceGroup = false;

    friend class ArrakisRenderContextVulkan;
};