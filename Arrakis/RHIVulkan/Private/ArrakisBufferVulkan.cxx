#include "RHIVulkan/Public/ArrakisBufferVulkan.h"

#include <cassert>
#include <cstring>

#include "RHIVulkan/Public/ArrakisCommandBufferVulkan.h"
#include "RHIVulkan/Public/ArrakisMemoryVulkan.h"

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
  : ArrakisBuffer(aType, aDescriptorIndex, aBindingIndex, aBlock),
    mDevice(aDevice),
    mDuration(ArrakisStorageDuration::TRANSIENT) {
    Create(std::forward<uint64_t>(aSize));
}

ArrakisBufferVulkan::ArrakisBufferVulkan(ArrakisDeviceVulkan* aDevice, ArrakisBufferType aType,
                                         const uint32_t aLocation, ArrakisBufferBlock* aBlock,
                                         uint64_t aSize)
  : ArrakisBuffer(aType, aLocation, aBlock),
    mDevice(aDevice),
    mDuration(ArrakisStorageDuration::TRANSIENT) {
    Create(std::forward<uint64_t>(aSize));
}

ArrakisBufferVulkan::ArrakisBufferVulkan(ArrakisDeviceVulkan* aDevice, ArrakisBufferType aType,
                                         const uint32_t& aDescriptorIndex,
                                         const uint32_t& aBindingIndex, ArrakisBufferBlock* aBlock,
                                         const ArrakisStorageDuration aDuration, uint64_t aSize)
  : ArrakisBuffer(aType, aDescriptorIndex, aBindingIndex, aBlock),
    mDevice(aDevice),
    mDuration(aDuration) {
    Create(std::forward<uint64_t>(aSize));
}

ArrakisBufferVulkan::ArrakisBufferVulkan(ArrakisDeviceVulkan* aDevice, ArrakisBufferType aType,
                                         const uint32_t aLocation, ArrakisBufferBlock* aBlock,
                                         const ArrakisStorageDuration aDuration, uint64_t aSize)
  : ArrakisBuffer(aType, aLocation, aBlock), mDevice(aDevice), mDuration(aDuration) {
    Create(std::forward<uint64_t>(aSize));
}

uint64_t ArrakisBufferVulkan::MapBufferType(const ArrakisBufferType& aType) const {
    switch (aType) {
        case ArrakisBufferType::STORAGE:
            return VK_BUFFER_USAGE_STORAGE_BUFFER_BIT;
        case ArrakisBufferType::VERTEX:
            return VK_BUFFER_USAGE_VERTEX_BUFFER_BIT;
        case ArrakisBufferType::INDEX:
            return VK_BUFFER_USAGE_INDEX_BUFFER_BIT;
        case ArrakisBufferType::UNIFORM:
            return VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT;
    }
}

void ArrakisBufferVulkan::Bind(const ArrakisDeviceVulkan* aDevice, VkDeviceMemory aMemory,
                               const VkDeviceSize aOffset) const {
    VkResult U_ASSERT_ONLY vResult;
    vResult = vkBindBufferMemory(aDevice->GetDevice(), mBuffer, aMemory, aOffset);
    assert(vResult == VK_SUCCESS);
}

void ArrakisBufferVulkan::UploadData(const void* aSource, size_t aSize) {
    void* data;
    // vkMapMemory(mDevice->GetDevice(), mMemory.GetMemory(), 0, aSize, 0, &data);
    // std::memcpy(data, aSource, aSize);
    // vkUnmapMemory(mDevice->GetDevice(), mMemory.GetMemory());
    vkMapMemory(mDevice->GetDevice(), mMemory, 0, aSize, 0, &data);
    std::memcpy(data, aSource, aSize);
    vkUnmapMemory(mDevice->GetDevice(), mMemory);
}

void ArrakisBufferVulkan::DownloadData(void* aDestination, size_t aSize) const {
    void* data;
    // vkMapMemory(mDevice->GetDevice(), mMemory.GetMemory(), 0, aSize, 0, &data);
    // std::memcpy(aDestination, data, aSize);
    // vkUnmapMemory(mDevice->GetDevice(), mMemory.GetMemory());
    vkMapMemory(mDevice->GetDevice(), mMemory, 0, aSize, 0, &data);
    std::memcpy(aDestination, data, aSize);
    vkUnmapMemory(mDevice->GetDevice(), mMemory);
}

void ArrakisBufferVulkan::Create(uint64_t aSize) {
    mSize = aSize;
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
        ArrakisMemory::GetBufferMemoryRequirements(mDevice->GetDevice(), mBuffer,
                                                   &vMemRequirements);

        uint32_t vMemoryPropFlags = 0;
        if (mDuration == ArrakisStorageDuration::PERMANENT) {
            vMemoryPropFlags = VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT;
        }
        else if (mDuration == ArrakisStorageDuration::TRANSIENT) {
            // does not work on nvidia
            //vMemoryPropFlags = VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT
            //                   | VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT;  //ONLY ON AMD -> HBC

            vMemoryPropFlags =
              VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

            // OLD IMPLEMENTATION : VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT
        }

        uint32_t vMemory = mDevice->Allocate(vMemRequirements.memoryTypeBits, vMemRequirements.size,
                                             vMemRequirements.alignment, vMemoryPropFlags);

        mMemory = reinterpret_cast<VkDeviceMemory>(vMemory);
        //mMemory.Allocate(mDevice, &vMemRequirements);
        //vkGetBufferMemoryRequirements(mDevice->GetDevice(), mBuffer, &mMemRequirements);
        //mMemory.Bind(mDevice, mBuffer, 0);
        Bind(mDevice, reinterpret_cast<VkDeviceMemory>(vMemory),
             0);  // TODO: clever packing of pointers
    }
    else {
        mBuffer = VK_NULL_HANDLE;
    }
}

VkBuffer ArrakisBufferVulkan::CreateBufferHandle(uint64_t aSize, VkBufferUsageFlags aFlags) {
    if (aSize > 0) {
        VkResult U_ASSERT_ONLY vResult;

        VkBufferCreateInfo vBufferInfo = {};
        vBufferInfo.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
        vBufferInfo.size = aSize;
        vBufferInfo.usage = aFlags | MapBufferType(mType);
        vBufferInfo.sharingMode = VK_SHARING_MODE_EXCLUSIVE;  //handle this later

        vResult = vkCreateBuffer(mDevice->GetDevice(), &vBufferInfo, nullptr, &mBuffer);
        assert(vResult == VK_SUCCESS);

        VkMemoryRequirements vMemRequirements;
        ArrakisMemory::GetBufferMemoryRequirements(mDevice->GetDevice(), mBuffer,
                                                   &vMemRequirements);

        uint32_t vMemoryPropFlags = 0;
        if (mDuration == ArrakisStorageDuration::PERMANENT) {
            vMemoryPropFlags = VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT;
        }
        else if (mDuration == ArrakisStorageDuration::TRANSIENT) {
            vMemoryPropFlags = VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT
                               | VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT;  //ONLY ON AMD -> HBC

            // NVIDIOTS : VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT
        }

        uint32_t vMemory = mDevice->Allocate(vMemRequirements.memoryTypeBits, vMemRequirements.size,
                                             vMemRequirements.alignment, vMemoryPropFlags);

        mMemory = reinterpret_cast<VkDeviceMemory>(vMemory);
        //mMemory.Allocate(mDevice, &vMemRequirements);
        //vkGetBufferMemoryRequirements(mDevice->GetDevice(), mBuffer, &mMemRequirements);
        //mMemory.Bind(mDevice, mBuffer, 0);
        Bind(mDevice, reinterpret_cast<VkDeviceMemory>(vMemory),
             0);  // TODO: clever packing of pointers

        return mBuffer;
    }
    else {
        return VK_NULL_HANDLE;
    }
}

VkDescriptorType ArrakisBufferVulkan::getDescriptorType() const {
    return MapToVulkanType(mType);
}

VkDescriptorType ArrakisBufferVulkan::MapToVulkanType(const ArrakisBufferType aType) {
    switch (aType) {
        case ArrakisBufferType::STORAGE:
            return VK_DESCRIPTOR_TYPE_STORAGE_BUFFER_DYNAMIC;
        case ArrakisBufferType::UNIFORM:
            return VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER_DYNAMIC;
    }
    assert(false);
}

void ArrakisBufferVulkan::Resize(ArrakisCommandBuffer* aCmdBuffer, uint64_t aSize) {
    if (aSize <= mSize) {
        return;
    }

    auto vCmdBuffer = dynamic_cast<ArrakisCommandBufferVulkan*>(aCmdBuffer);

    auto vDstBuffer =
      CreateBufferHandle(aSize, VK_BUFFER_USAGE_TRANSFER_DST_BIT | MapBufferType(mType));

    vCmdBuffer->CopyBuffersVulkan(&mBuffer, &vDstBuffer, 0, 0, mSize);
    //TODO: good question to support allocation types such as  |..|Allocated|
    mSize = aSize;
    //destroy after execution is done on it
    //tell allocator to free up space
}