#pragma once 

#include "ArrakisBuffer.h"
#include "ArrakisDeviceVulkan.h"
#include "vulkan.h"

class ArrakisBufferVulkan
{
public:
    template<typename T>
    ArrakisBufferVulkan(ArrakisBuffer<T>&& aBuffer, uint64_t aSize) : mBuffer(aBuffer)
    {
        mBuffer->SetSize(aSize);
    }

    ArrakisBufferVulkan(ArrakisDeviceVulkan* aDevice, const ArrakisBufferType& aType, const uint32_t& aDescriptorIndex,
                        const uint32_t& aBindingIndex, uint64_t aSize);

    inline uint64_t MapBufferType(const ArrakisBufferType& aType) const;

private:
    VkBuffer mBuffer;
};