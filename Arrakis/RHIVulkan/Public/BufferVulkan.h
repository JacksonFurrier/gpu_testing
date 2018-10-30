#pragma once

#include "RHI/Public/Buffer.h"
#include "RHIVulkan/Private/DeviceVulkan.h"

class BufferVulkan final : public Buffer
{
  public:
    BufferVulkan() {}

    BufferVulkan(DeviceVulkan* aDevice, BufferType aType,
                        const uint32_t& aDescriptorIndex, const uint32_t& aBindingIndex,
                        BufferBlock* aBlock, uint64_t aSize);

    BufferVulkan(DeviceVulkan* aDevice, BufferType aType,
                        const uint32_t aLocation, BufferBlock* aBlock, uint64_t aSize);

    BufferVulkan(DeviceVulkan* aDevice, BufferType aType,
                        const uint32_t& aDescriptorIndex, const uint32_t& aBindingIndex,
                        BufferBlock* aBlock, const StorageDuration aDuration,
                        uint64_t aSize);

    BufferVulkan(DeviceVulkan* aDevice, BufferType aType,
                        const uint32_t aLocation, BufferBlock* aBlock,
                        const StorageDuration aDuration, uint64_t aSize);

    inline uint64_t MapBufferType(const BufferType& aType) const;

    void Bind(const DeviceVulkan* aDevice, VkDeviceMemory aMemory,
              const VkDeviceSize aOffset) const;

    void UploadData(const void* aSource, size_t aSize) final override;
    void DownloadData(void* aDestination, size_t aSize) const final override;

    VkBuffer getBuffer() const { return mBuffer; }

    void Create(uint64_t aSize);
    void Resize(CommandBuffer* aCmdBuffer, uint64_t aSize) override;

    VkDescriptorType getDescriptorType() const;
    static VkDescriptorType MapToVulkanType(const BufferType aType);

    friend class CommandBufferVulkan;

  private:
    VkBuffer CreateBufferHandle(uint64_t aSize, VkBufferUsageFlags aFlags);

    DeviceVulkan* mDevice;
    VkBuffer mBuffer;
    VkDeviceMemory mMemory;
    //MemoryVulkan mMemory;
    StorageDuration mDuration;
};