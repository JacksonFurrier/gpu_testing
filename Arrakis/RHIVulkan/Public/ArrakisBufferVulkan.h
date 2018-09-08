#pragma once

#include "RHI/Public/ArrakisBuffer.h"
#include "RHIVulkan/Private/ArrakisDeviceVulkan.h"

class ArrakisBufferVulkan final : public ArrakisBuffer
{
  public:
    ArrakisBufferVulkan() {}

    ArrakisBufferVulkan(ArrakisDeviceVulkan* aDevice, ArrakisBufferType aType,
                        const uint32_t& aDescriptorIndex, const uint32_t& aBindingIndex,
                        ArrakisBufferBlock* aBlock, uint64_t aSize);

    ArrakisBufferVulkan(ArrakisDeviceVulkan* aDevice, ArrakisBufferType aType,
                        const uint32_t aLocation, ArrakisBufferBlock* aBlock, uint64_t aSize);

    ArrakisBufferVulkan(ArrakisDeviceVulkan* aDevice, ArrakisBufferType aType,
                        const uint32_t& aDescriptorIndex, const uint32_t& aBindingIndex,
                        ArrakisBufferBlock* aBlock, const ArrakisStorageDuration aDuration,
                        uint64_t aSize);

    ArrakisBufferVulkan(ArrakisDeviceVulkan* aDevice, ArrakisBufferType aType,
                        const uint32_t aLocation, ArrakisBufferBlock* aBlock,
                        const ArrakisStorageDuration aDuration, uint64_t aSize);

    inline uint64_t MapBufferType(const ArrakisBufferType& aType) const;

    void Bind(const ArrakisDeviceVulkan* aDevice, VkDeviceMemory aMemory,
              const VkDeviceSize aOffset) const;

    void UploadData(const void* aSource, size_t aSize) final override;
    void DownloadData(void* aDestination, size_t aSize) const final override;

    VkBuffer getBuffer() const { return mBuffer; }

    void Create(uint64_t aSize);
    void Resize(ArrakisCommandBuffer* aCmdBuffer, uint64_t aSize) override;

    VkDescriptorType getDescriptorType() const;
    static VkDescriptorType MapToVulkanType(const ArrakisBufferType aType);

    friend class ArrakisCommandBufferVulkan;

  private:
    VkBuffer CreateBufferHandle(uint64_t aSize, VkBufferUsageFlags aFlags);

    ArrakisDeviceVulkan* mDevice;
    VkBuffer mBuffer;
    VkDeviceMemory mMemory;
    //ArrakisMemoryVulkan mMemory;
    ArrakisStorageDuration mDuration;
};