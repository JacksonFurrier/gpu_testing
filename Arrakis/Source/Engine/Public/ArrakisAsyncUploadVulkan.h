#pragma once
#include <vulkan/vulkan.h>

class ArrakisAsyncUploadVulkan
{
public:
	void UploadToGPUMapped(void* aDataPtr, uint32_t aSize = VK_WHOLE_SIZE);
	void UploadToGPUCmdBuffer(void* aDataPtr, uint32_t aSize = VK_WHOLE_SIZE);
	
private:
	void AllocateResources(const VkDevice& aDevice, const VkDeviceMemory& aDevMemory, const void* aDataPtr, const uint64_t& aSize) const;
};