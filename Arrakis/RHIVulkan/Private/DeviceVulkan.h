#pragma once

#include <array>
#include <vector>

#include "Core/Public/UniquePtr.h"
#include "RHIVulkan/Private/RHIVulkanPrivate.h"
#include "RHIVulkan/Public/ConfigurationVulkan.h"

enum QueueIndex : uint8_t
{
    Graphics = 0,
    Compute = 1,
    Transfer = 2
};

class QueueManagerVulkan;
class GPUAllocator;
class DeviceVulkan
{
  public:
    DeviceVulkan(VkPhysicalDevice aDevice);
    DeviceVulkan(bool aHasMultiAdapter);

    ~DeviceVulkan();

    void InitDevice();
    void CreateDevice();
    const VkDevice GetDevice() const;

#ifdef VULKAN_DEVICE_GROUP_ENABLED
    void CreateDeviceGroup(const VkInstance& aInstance);
#endif

    void GetDeviceExtensions(std::vector<const char*>& aDeviceExtensions,
                             std::vector<const char*>& aDeviceLayers, bool& aDebugMarkers);

    const VkPhysicalDeviceMemoryProperties& getMemProperties() const { return mMemProperties; }

    QueueManagerVulkan* GetQueueManager() { return mQueueManager.get(); }
    const QueueManagerVulkan* GetQueueManager() const { return mQueueManager.get(); }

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

    UniquePtr<QueueManagerVulkan> mQueueManager;
    UniquePtr<GPUAllocator> mAllocator;
    const bool mIsDeviceGroup = false;

    friend class RenderContextVulkan;
};