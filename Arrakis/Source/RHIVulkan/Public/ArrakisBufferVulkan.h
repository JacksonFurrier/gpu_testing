#pragma once 

#include "ArrakisBuffer.h"
#include "ArrakisDeviceVulkan.h"

class ArrakisBufferVulkan final : public ArrakisBuffer
{
public:
    ArrakisBufferVulkan() {}

    ArrakisBufferVulkan(ArrakisDeviceVulkan* aDevice, ArrakisBufferType aType, const uint32_t& aDescriptorIndex, const uint32_t& aBindingIndex, ArrakisBufferBlock* aBlock, uint64_t aSize);

    ArrakisBufferVulkan(ArrakisDeviceVulkan* aDevice, ArrakisBufferType aType, const uint32_t aLocation, ArrakisBufferBlock* aBlock, uint64_t aSize);

    inline uint64_t MapBufferType(const ArrakisBufferType& aType) const;

    void Bind(const ArrakisDeviceVulkan* aDevice, VkDeviceMemory aMemory, const VkDeviceSize aOffset) const;

    void UploadData() final override;

    void DownloadData() final override;

private:
    VkBuffer mBuffer;
};