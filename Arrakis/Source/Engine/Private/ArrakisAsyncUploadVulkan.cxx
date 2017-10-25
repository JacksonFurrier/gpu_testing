#include "ArrakisAsyncUploadVulkan.h"
#include "ArrakisMemPool.h"

#include <unordered_map>
#include <cassert>

#if defined(NDEBUG) && defined(__GNUC__)
	#define U_ASSERT_ONLY __attribute__((unused))
#else
	#define U_ASSERT_ONLY
#endif

void ArrakisAsyncUploadVulkan::UploadToGPUMapped(void* aDataPtr, uint32_t aSize)
{
	//VkResult U_ASSERT_ONLY vResult;

	//void* vMappedMemory = nullptr; //bad bad bad solution for now

	//bool IsMemoryAllocated = ArrakisMemPool::AllocateMemory(aDataPtr);

	//const VkDevice& vDevice = ArrakisMemPool::GetResourceSlot<VkDevice>(aDataPtr);
	//const VkDeviceMemory& vDevMemory = ArrakisMemPool::GetResourceSlot<VkDeviceMemory>(aDataPtr);
	//
	//if (!IsMemoryAllocated)
	//	AllocateResources(vDevice, vDevMemory, aDataPtr, aSize);

	//vResult = vkMapMemory(vDevice, vDevMemory, 0, aSize, 0, &vMappedMemory);
	//assert(vResult == VK_SUCCESS);

	//memcpy(vMappedMemory, aDataPtr, aSize);

	//vkUnmapMemory(vDevice, vDevMemory);
}

void ArrakisAsyncUploadVulkan::AllocateResources(const VkDevice& aDevice, const VkDeviceMemory& aDevMemory, const void* aDataPtr, const uint64_t& aSize) const
{
	//VkResult U_ASSERT_ONLY vResult;

	//VkDeviceSize vDeviceSize = aSize;
	////for testing purposes

	//VkBufferCreateInfo vBufferInfo = {};
	//vBufferInfo.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
	//vBufferInfo.size = vDeviceSize;
	//vBufferInfo.usage = VK_BUFFER_USAGE_STORAGE_BUFFER_BIT | VK_BUFFER_USAGE_TRANSFER_SRC_BIT;
	//vBufferInfo.sharingMode = VK_SHARING_MODE_EXCLUSIVE; //LATER CHANGE IT FOR USAGE FOR RENDERING QUEUES

	//const VkBuffer& vBuffer = ArrakisMemPool::GetResourceSlot<VkBuffer>(aDataPtr, aSize);
	//vResult = vkCreateBuffer(aDevice, &vBufferInfo, nullptr, vBuffer);
	//assert(vResult == VK_SUCCESS);


	//VkMemoryRequirements vBufferMemReqs;
	//vkGetBufferMemoryRequirements(aDevice, vBuffer, &vBufferMemReqs);

	//VkMemoryAllocateInfo vMemoryInfo = {};
	//vMemoryInfo.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
	//vMemoryInfo.allocationSize = vDeviceSize + vBufferMemReqs.size; //what the hell
	//vMemoryInfo.memoryTypeIndex = aMemoryTypeIndex;

	//vResult = vkAllocateMemory(aDevice, &vMemoryInfo, nullptr,  );
	//assert(vResult == VK_SUCCESS);

}

void ArrakisAsyncUploadVulkan::UploadToGPUCmdBuffer(void* aDataPtr, uint32_t aSize)
{
	

}