#pragma once

#include "RHI/Public/ArrakisBuffer.h"
#include "RHIVulkan/Private/ArrakisDeviceVulkan.h"
#include "RHIVulkan/Public/ArrakisMemoryVulkan.h"

class ArrakisBufferVulkan final : public ArrakisBuffer
{
  public:
    ArrakisBufferVulkan() {}

    ArrakisBufferVulkan(ArrakisDeviceVulkan* aDevice, ArrakisBufferType aType,
                        const uint32_t& aDescriptorIndex, const uint32_t& aBindingIndex,
                        ArrakisBufferBlock* aBlock, uint64_t aSize);

    ArrakisBufferVulkan(ArrakisDeviceVulkan* aDevice, ArrakisBufferType aType,
                        const uint32_t aLocation, ArrakisBufferBlock* aBlock, uint64_t aSize);

    inline uint64_t MapBufferType(const ArrakisBufferType& aType) const;

    void Bind(const ArrakisDeviceVulkan* aDevice, VkDeviceMemory aMemory,
              const VkDeviceSize aOffset) const;

    void UploadData() final override;

    void DownloadData() final override;

    VkBuffer getBuffer() const { return mBuffer; }

    void Create(uint64_t&& aSize);

    VkDescriptorType getDescriptorType() const;
    static VkDescriptorType MapToVulkanType(const ArrakisBufferType aType);

  private:
    ArrakisDeviceVulkan* mDevice;
    VkBuffer mBuffer;
    ArrakisMemoryVulkan mMemory;
};