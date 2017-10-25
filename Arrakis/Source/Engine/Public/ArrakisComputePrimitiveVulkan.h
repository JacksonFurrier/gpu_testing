#pragma once

#include <iostream>
#include <vector>
#include <vulkan/vulkan.h>
#include <unordered_map>

#include "ArrakisComputePrimitive.h"

/*
 *Different logic was implied here that ComputeObject is rather just a configurer of the data stored by 
 *ArrakisComputeObjectVulkan, where ArrakisRenderingObject is a something shallow line between the assets
 *and buffers involved in the rendering of the models themselves
 */

class ArrakisComputePrimitiveVulkan : public ArrakisComputePrimitive
{
public:
	ArrakisComputePrimitiveVulkan();

	void AllocateResources() override;						   
	void AllocateResources(const VkDevice& aDevice, const std::vector<VkMemoryPropertyFlags>& aMemoryFlags, VkBuffer& aBuffer, const uint32_t& aMemoryTypeIndex);
    void AllocateResources(const VkDevice& aDevice, const std::vector<VkMemoryPropertyFlags>& aMemoryFlags,
                           VkBuffer& aBuffer, VkBufferCreateInfo& aBufferCreateInfo, const uint32_t& aMemoryTypeIndex);

	void UploadDataMapped(const VkDevice& aDevice, VkBuffer& aBuffer, void* aDataPtr, uint32_t aSize = VK_WHOLE_SIZE, uint64_t aOffset = 0);
	//void UploadDataBuffer(const VkCommandBuffer& aBuffer, VkBuffer& aSrcBuffer, void* aDataPtr, uint32_t aSize = VK_WHOLE_SIZE);

	void DownloadData(const VkDevice& aDevice, VkBuffer& aBuffer, void* aDataPtr, uint32_t aSize = VK_WHOLE_SIZE);
    
	~ArrakisComputePrimitiveVulkan();
	void BindBufferMemory(VkDevice& aDevice, VkBuffer& aBuffer, size_t aOffset = 0 );



private:
	void AllocateMemory(const VkDevice& aDevice, const std::vector<VkMemoryPropertyFlags>& aMemoryFlags, VkBuffer& aBuffer, uint32_t aMemoryTypeIndex);    

	struct DeviceProps
	{
		VkDeviceMemory mMemory;
		VkDeviceSize mSize;
	};

	std::unordered_map<VkBuffer, DeviceProps> mMemoryMap;		
};