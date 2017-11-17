#include "ArrakisDeviceVulkan.h"
#include <cassert>

ArrakisDeviceVulkan::ArrakisDeviceVulkan(VkPhysicalDevice aDevice) 
    : mPhysDevice(aDevice),
      mDevice(VK_NULL_HANDLE)
{
}

ArrakisDeviceVulkan::ArrakisDeviceVulkan(bool aHasMultiAdapter)
    : mPhysDevice(VK_NULL_HANDLE),
      mDevice(VK_NULL_HANDLE),
      mIsDeviceGroup(aHasMultiAdapter)
{
}

ArrakisDeviceVulkan::~ArrakisDeviceVulkan()
{
  if(mDevice != VK_NULL_HANDLE)
  {
    //implement cleanup function
    mDevice = VK_NULL_HANDLE;
  }
}

#ifdef VULKAN_DEVICE_GROUP_ENABLED
  void ArrakisDeviceVulkan::CreateDeviceGroup(const VkInstance& aInstance)
  {
    if(mIsDeviceGroup)
    {
      VkDeviceCreateInfo vDeviceCreateInfo = { VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO };
      // (not shown) fill out vDeviceCreateInfo as usual.
      uint32_t vDeviceGroupCount = 0;
      VkPhysicalDeviceGroupPropertiesKHX *vProps = nullptr;

      // Query the number of device groups
      vkEnumeratePhysicalDeviceGroupsKHX(aInstance, &vDeviceGroupCount, nullptr);

      // Allocate and initialize structures to query the device groups
      vProps = new VkPhysicalDeviceGroupPropertiesKHX[vDeviceGroupCount*sizeof(VkPhysicalDeviceGroupPropertiesKHX)];

      for (i = 0; i < vDeviceGroupCount; ++i) {
          vProps[i].sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_GROUP_PROPERTIES_KHX;
          vProps[i].pNext = nullptr;
      }
      vkEnumeratePhysicalDeviceGroupsKHX(aInstance, &vDeviceGroupCount, vProps);

      // If the first device group has more than one physical device. create
      // a logical device using all of the physical devices.
      VkDeviceGroupDeviceCreateInfoKHX vDeviceGroupInfo = { VK_STRUCTURE_TYPE_DEVICE_GROUP_DEVICE_CREATE_INFO_KHX };
      if (vProps[0].physicalDeviceCount > 1) {
          vDeviceGroupInfo.physicalDeviceCount = vProps[0].physicalDeviceCount;
          vDeviceGroupInfo.pPhysicalDevices = vProps[0].physicalDevices;
          vDeviceCreateInfo.pNext = &vDeviceGroupInfo;
      }

      vkCreateDevice(vProps[0].physicalDevices[0], &vDeviceCreateInfo, nullptr, &mDevice);
      
      delete[] props;
    }
    else
    {
      //log bad usage
      return; 
    }
  }
#endif

void ArrakisDeviceVulkan::CreateDevice()
{
  assert(mDevice == VK_NULL_HANDLE);

  VkResult vResult;

  VkDeviceCreateInfo vDeviceCreateInfo = { VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO };

  std::vector<std::string> vDeviceExtensions;
	std::vector<std::string> vValidationLayers;

  bool vIsDebugMarkerSupported = false;
  GetDeviceExtensions(vDeviceExtensions, vValidationLayers, vIsDebugMarkerSupported);

  vDeviceCreateInfo.enabledExtensionCount = vDeviceExtensions.size();
	vDeviceCreateInfo.ppEnabledExtensionNames = reinterpret_cast<const char* const*>(vDeviceExtensions.data());

	vDeviceCreateInfo.enabledLayerCount = vValidationLayers.size();
	vDeviceCreateInfo.ppEnabledLayerNames = (vDeviceCreateInfo.enabledLayerCount > 0) ? 
                                          reinterpret_cast<const char* const*>(vValidationLayers.data()) : nullptr;
    
  uint32_t vQueueCount = 0;
  vkGetPhysicalDeviceQueueFamilyProperties(mPhysDevice, &vQueueCount, nullptr);
  assert(vQueueCount >= 1);

  mQueueProps.resize(vQueueCount);
  vkGetPhysicalDeviceQueueFamilyProperties(mPhysDevice, &vQueueCount, mQueueProps.data());

  int32_t vGraphicsQueueFamily = -1;
  
  for (uint32_t vIndex = 0; vIndex < vQueueCount; vIndex++)
  {
      const VkQueueFamilyProperties& vQueue = mQueueProps[vIndex];      
      	
      if (vGraphicsQueueFamily < 0 && ((vQueue.queueFlags & VK_QUEUE_GRAPHICS_BIT) == VK_QUEUE_GRAPHICS_BIT)){
          vGraphicsQueueFamily = vIndex;
      }    
  }
  //set up all features with extensions and else


  //TODO
  vResult = vkCreateDevice(mPhysDevice, &vDeviceCreateInfo, nullptr, &mDevice);
  assert(vResult == VK_SUCCESS);

  #if VULKAN_HAS_DRAW_MARKERS_ENABLED

  #endif
}