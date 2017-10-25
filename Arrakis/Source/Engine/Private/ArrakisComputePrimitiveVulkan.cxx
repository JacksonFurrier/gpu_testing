#include "ArrakisComputePrimitiveVulkan.h"
#include <cassert>
#include "ArrakisVulkanCommon.h"

#if defined(NDEBUG) && defined(__GNUC__)
	#define U_ASSERT_ONLY __attribute__((unused))
#else
	#define U_ASSERT_ONLY
#endif

ArrakisComputePrimitiveVulkan::ArrakisComputePrimitiveVulkan()
{

}

void ArrakisComputePrimitiveVulkan::AllocateResources()
{

}
 
void ArrakisComputePrimitiveVulkan::AllocateResources(const VkDevice& aDevice, const std::vector<VkMemoryPropertyFlags>& aMemoryFlags, VkBuffer& aBuffer, const uint32_t& aMemoryTypeIndex)
{	
	VkResult U_ASSERT_ONLY vResult;

	VkDeviceSize vDeviceSize = 256;
	 //for testing purposes

	VkBufferCreateInfo vBufferInfo = {};
	vBufferInfo.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
	vBufferInfo.size = vDeviceSize;
	vBufferInfo.usage = VK_BUFFER_USAGE_STORAGE_BUFFER_BIT | VK_BUFFER_USAGE_TRANSFER_SRC_BIT;
	vBufferInfo.sharingMode = VK_SHARING_MODE_EXCLUSIVE; //LATER CHANGE IT FOR USAGE FOR RENDERING QUEUES

	vResult = vkCreateBuffer(aDevice, &vBufferInfo, nullptr, &aBuffer);
	assert(vResult == VK_SUCCESS);
	
	mMemoryMap.insert({ aBuffer, DeviceProps{ nullptr , vDeviceSize} });
	AllocateMemory(aDevice, aMemoryFlags, aBuffer, aMemoryTypeIndex);
}

void ArrakisComputePrimitiveVulkan::AllocateResources(const VkDevice& aDevice, const std::vector<VkMemoryPropertyFlags>& aMemoryFlags, VkBuffer& aBuffer, VkBufferCreateInfo& aBufferCreateInfo, const uint32_t& aMemoryTypeIndex)
{
    VkResult U_ASSERT_ONLY vResult;

    vResult = vkCreateBuffer(aDevice, &aBufferCreateInfo, nullptr, &aBuffer);
    assert(vResult == VK_SUCCESS);

    mMemoryMap.insert({ aBuffer, DeviceProps{ nullptr , aBufferCreateInfo.size } });
    AllocateMemory(aDevice, aMemoryFlags, aBuffer, aMemoryTypeIndex);
}


void ArrakisComputePrimitiveVulkan::AllocateMemory(const VkDevice& aDevice, const std::vector<VkMemoryPropertyFlags>& aMemoryFlags, VkBuffer& aBuffer, uint32_t aMemoryTypeIndex)
{
	VkResult U_ASSERT_ONLY vResult;

	std::unordered_map<VkBuffer, DeviceProps>::iterator vMemoryMapIt;

	vMemoryMapIt = mMemoryMap.find(aBuffer);
	if (vMemoryMapIt == mMemoryMap.end())
		return;

	VkDeviceSize& vDeviceSize = vMemoryMapIt->second.mSize;	
    std::cout << vDeviceSize << std::endl;

	VkDeviceMemory& vDeviceMemory = vMemoryMapIt->second.mMemory;
    std::cout << vDeviceMemory << std::endl;

	VkMemoryRequirements vBufferMemReqs;
	vkGetBufferMemoryRequirements(aDevice, aBuffer, &vBufferMemReqs);
	
	VkMemoryAllocateInfo vMemoryInfo = {};
	vMemoryInfo.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
	vMemoryInfo.allocationSize = vDeviceSize + vBufferMemReqs.size; //what the hell
    VkBool32 vMemResult = Vulkan::GetMemoryType(vBufferMemReqs.memoryTypeBits, aMemoryTypeIndex, &vMemoryInfo.memoryTypeIndex, aMemoryFlags);
    assert(vMemResult == VK_TRUE);
    
	vResult = vkAllocateMemory(aDevice, &vMemoryInfo, nullptr, &vDeviceMemory);
	assert(vResult == VK_SUCCESS);
}

void ArrakisComputePrimitiveVulkan::UploadDataMapped(const VkDevice& aDevice, VkBuffer& aBuffer, void* aDataPtr, uint32_t aSize, uint64_t aOffset)
{
	VkResult U_ASSERT_ONLY vResult;

	void* vMappedMemory = nullptr; //bad bad bad solution for now

	std::unordered_map<VkBuffer, DeviceProps>::iterator vMemoryMapIt;

	vMemoryMapIt = mMemoryMap.find(aBuffer);
	if (vMemoryMapIt == mMemoryMap.end())
		return;

	VkDeviceMemory& vMemory = vMemoryMapIt->second.mMemory;

	vResult = vkMapMemory(aDevice, vMemory, 0, aSize, 0, &vMappedMemory);
	assert(vResult == VK_SUCCESS);

	memcpy(vMappedMemory, aDataPtr, aSize);

	vkUnmapMemory(aDevice, vMemory); //clean up magic
}

//void ArrakisComputePrimitiveVulkan::UploadDataBuffer(const VkDevice& aDevice, VkBuffer& aBuffer, void* aDataPtr, uint32_t aSize)
//{
//	VkResult U_ASSERT_ONLY vResult;
//
//	vkCmdCopyBuffer()
//}


void ArrakisComputePrimitiveVulkan::DownloadData(const VkDevice& aDevice, VkBuffer& aBuffer, void* aDataPtr, uint32_t aSize)
{
	VkResult U_ASSERT_ONLY vResult;

	std::unordered_map<VkBuffer, DeviceProps>::iterator vMemoryMapIt;

	vMemoryMapIt = mMemoryMap.find(aBuffer);
	if (vMemoryMapIt == mMemoryMap.end())
		return;

	VkDeviceMemory& vMemory = vMemoryMapIt->second.mMemory;


	void* vPtr = nullptr;
	vResult = vkMapMemory(aDevice, vMemory, 0, aSize, 0, &vPtr);
	assert(vResult == VK_SUCCESS);

	memcpy(aDataPtr, vPtr, aSize); //pretty dangerous
	//const uint32_t* vPtr = static_cast<uint32_t*>(aDataPtr);
	//works!
	//for (uint32_t i = 0; i < 64; ++i)
	//{
	//	std::cout << vPtr[i] <<std::endl;
	//}

	vkUnmapMemory(aDevice, vMemory); //clean up magic
}

void ArrakisComputePrimitiveVulkan::BindBufferMemory(VkDevice& aDevice, VkBuffer& aBuffer, size_t aOffset)
{
	VkResult U_ASSERT_ONLY vResult;

	std::unordered_map<VkBuffer, DeviceProps>::iterator vMemoryMapIt;

	vMemoryMapIt = mMemoryMap.find(aBuffer);
	if (vMemoryMapIt == mMemoryMap.end())
		return;

	VkDeviceMemory& vMemory = vMemoryMapIt->second.mMemory;

	vResult = vkBindBufferMemory(aDevice, aBuffer, vMemory, aOffset);
	assert(vResult == VK_SUCCESS);
}

ArrakisComputePrimitiveVulkan::~ArrakisComputePrimitiveVulkan()
{
	
}

