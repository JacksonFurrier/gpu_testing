#pragma once 

#include "ArrakisBuffer.h"
#include "ArrakisDeviceVulkan.h"
#include <vulkan/vulkan.h>

class ArrakisBufferVulkan
{
public:
    ArrakisBufferVulkan() {}

    ArrakisBufferVulkan(ArrakisDeviceVulkan* aDevice, const ArrakisBufferType& aType, const uint32_t& aDescriptorIndex,
                        const uint32_t& aBindingIndex, uint64_t aSize);

    inline uint64_t MapBufferType(const ArrakisBufferType& aType) const;

    void Bind(const ArrakisDeviceVulkan* aDevice, VkDeviceMemory aMemory, const VkDeviceSize aOffset) const;

private:
    VkBuffer mBuffer;
};