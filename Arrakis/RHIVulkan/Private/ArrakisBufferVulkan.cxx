#include "RHIVulkan/Public/ArrakisBufferVulkan.h"
#include <cassert>

#if defined(NDEBUG) && defined(__GNUC__)
#    define U_ASSERT_ONLY __attribute__((unused))
#else
#    define U_ASSERT_ONLY
#endif

//The buffer is not created when 0 size is passed as argument, instead it will be created by the FrameGraphBuilder after
//the shader resources will have been bound

ArrakisBufferVulkan::ArrakisBufferVulkan(ArrakisDeviceVulkan* aDevice, ArrakisBufferType aType,
                                         const uint32_t& aDescriptorIndex,
                                         const uint32_t& aBindingIndex, ArrakisBufferBlock* aBlock,
                                         uint64_t aSize)
  : ArrakisBuffer(aType, aDescriptorIndex, aBindingIndex, aBlock), mDevice(aDevice) {
    Create(std::forward<uint64_t>(aSize));
}

ArrakisBufferVulkan::ArrakisBufferVulkan(ArrakisDeviceVulkan* aDevice, ArrakisBufferType aType,
                                         const uint32_t aLocation, ArrakisBufferBlock* aBlock,
                                         uint64_t aSize)
  : ArrakisBuffer(aType, aLocation, aBlock), mDevice(aDevice) {
    Create(std::forward<uint64_t>(aSize));
}

uint64_t ArrakisBufferVulkan::MapBufferType(const ArrakisBufferType& aType) const {
    if (aType == ArrakisBufferType::STORAGE)
        return VK_BUFFER_USAGE_STORAGE_BUFFER_BIT;
}

void ArrakisBufferVulkan::Bind(const ArrakisDeviceVulkan* aDevice, VkDeviceMemory aMemory,
                               const VkDeviceSize aOffset) const {
    VkResult U_ASSERT_ONLY vResult;
    vResult = vkBindBufferMemory(aDevice->GetDevice(), mBuffer, aMemory, aOffset);
    assert(vResult == VK_SUCCESS);
}

void ArrakisBufferVulkan::UploadData() {
}

void ArrakisBufferVulkan::DownloadData() {
}

void ArrakisBufferVulkan::Create(uint64_t&& aSize) {
    SetSize(std::move(aSize));
    if (aSize > 0) {
        VkResult U_ASSERT_ONLY vResult;

        VkBufferCreateInfo vBufferInfo = {};
        vBufferInfo.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
        vBufferInfo.size = aSize;
        vBufferInfo.usage = MapBufferType(mType);
        vBufferInfo.sharingMode = VK_SHARING_MODE_EXCLUSIVE;  //handle this later

        vResult = vkCreateBuffer(mDevice->GetDevice(), &vBufferInfo, nullptr, &mBuffer);
        assert(vResult == VK_SUCCESS);

        VkMemoryRequirements vMemRequirements;
        ArrakisBufferAllocatorVulkan::GetBufferMemoryRequirements(mDevice->GetDevice(), mBuffer,
                                                                  &vMemRequirements);
        mMemory.Allocate(mDevice, &vMemRequirements);
        //vkGetBufferMemoryRequirements(mDevice->GetDevice(), mBuffer, &mMemRequirements);
        mMemory.Bind(mDevice, mBuffer, 0);
    }
    else {
        mBuffer = VK_NULL_HANDLE;
    }
}

VkDescriptorType ArrakisBufferVulkan::getDescriptorType() const {
    return MapToVulkanType(mType);
}

VkDescriptorType ArrakisBufferVulkan::MapToVulkanType(const ArrakisBufferType aType) {
    if (aType == ArrakisBufferType::STORAGE) {
        return VK_DESCRIPTOR_TYPE_STORAGE_BUFFER_DYNAMIC;
    }
}