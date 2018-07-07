#include "ArrakisBufferVulkan.h"
#include <cassert>

#if defined(NDEBUG) && defined(__GNUC__)
    #define U_ASSERT_ONLY __attribute__((unused))
#else
    #define U_ASSERT_ONLY
#endif

ArrakisBufferVulkan::ArrakisBufferVulkan(ArrakisDeviceVulkan* aDevice, ArrakisBufferType aType, const uint32_t& aDescriptorIndex, const uint32_t& aBindingIndex, ArrakisBufferBlock* aBlock, uint64_t aSize)
    :
     ArrakisBuffer(aType, aDescriptorIndex, aBindingIndex, aBlock)
{
    VkResult U_ASSERT_ONLY vResult;

    VkBufferCreateInfo vBufferInfo = {};
    vBufferInfo.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
    vBufferInfo.size = aSize;
    vBufferInfo.usage = MapBufferType(aType);
    vBufferInfo.sharingMode = VK_SHARING_MODE_EXCLUSIVE; //handle this later

    vResult = vkCreateBuffer( aDevice->GetDevice(), &vBufferInfo, nullptr, &mBuffer);
    assert(vResult == VK_SUCCESS);
}

ArrakisBufferVulkan::ArrakisBufferVulkan(ArrakisDeviceVulkan* aDevice, ArrakisBufferType aType,
                                         const uint32_t aLocation, ArrakisBufferBlock* aBlock, uint64_t aSize)
    : 
     ArrakisBuffer(aType, aLocation, aBlock)
{
    VkResult U_ASSERT_ONLY vResult;

    VkBufferCreateInfo vBufferInfo = {};
    vBufferInfo.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
    vBufferInfo.size = aSize;
    vBufferInfo.usage = MapBufferType(aType);
    vBufferInfo.sharingMode = VK_SHARING_MODE_EXCLUSIVE; //handle this later

    vResult = vkCreateBuffer( aDevice->GetDevice(), &vBufferInfo, nullptr, &mBuffer);
    assert(vResult == VK_SUCCESS);
}

uint64_t ArrakisBufferVulkan::MapBufferType(const ArrakisBufferType& aType) const
{
    if(aType == ArrakisBufferType::STORAGE)
        return VK_BUFFER_USAGE_STORAGE_BUFFER_BIT;
}

void ArrakisBufferVulkan::Bind(const ArrakisDeviceVulkan* aDevice, VkDeviceMemory aMemory, const VkDeviceSize aOffset) const
{
    VkResult U_ASSERT_ONLY vResult;
    vResult = vkBindBufferMemory(aDevice->GetDevice(), mBuffer, aMemory, aOffset);
    assert(vResult == VK_SUCCESS);
}

void ArrakisBufferVulkan::UploadData()
{

}

void ArrakisBufferVulkan::DownloadData()
{

}