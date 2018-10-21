#pragma once

#include <array>
#include <vector>

#include "Core/Public/UniquePtr.h"
#include "RHIVulkan/Private/ArrakisRHIVulkanPrivate.h"
#include "RHIVulkan/Public/ArrakisConfigurationVulkan.h"

enum QueueIndex : uint8_t
{
    Graphics = 0,
    Compute = 1,
    Transfer = 2
};

class ArrakisQueueManagerVulkan;
class ArrakisGPUAllocator;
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

    ArrakisQueueManagerVulkan* GetQueueManager() { return mQueueManager.get(); }
    const ArrakisQueueManagerVulkan* GetQueueManager() const { return mQueueManager.get(); }

    VkFormat FindSupportedFormat(const std::vector<VkFormat>& aCandidates, VkImageTiling aTiling,
                                 VkFormatFeatureFlags aFeatures) const;
    uint32_t FindMemoryType(uint32_t aTypeFilter, VkMemoryPropertyFlags aProperties) const;

    uint32_t Allocate(uint32_t aMemoryType, uint32_t aSize, uint32_t aAlignment,
                      uint32_t aProperties);

  private:
    VkDevice mDevice;
    VkPhysicalDevice mPhysDevice;
    VkPhysicalDeviceProperties mPhysDeviceProps;
    VkPhysicalDeviceFeatures mPhysDeviceFeatures;
    VkPhysicalDeviceMemoryProperties mMemProperties;

    std::vector<VkQueueFamilyProperties> mQueueProps;
    //std::array<uint32_t, 3> mQueueFamily;

    UniquePtr<ArrakisQueueManagerVulkan> mQueueManager;
    UniquePtr<ArrakisGPUAllocator> mAllocator;
    const bool mIsDeviceGroup = false;

    friend class ArrakisRenderContextVulkan;
};