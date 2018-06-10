#pragma once
#include "ArrakisFrameGraphMutableResource.h"
#include <stdint.h>

enum class ArrakisBufferType : uint8_t
{
    UNIFORM,
    STORAGE,
    TRANSFER_SRC,
    TRANSFER_DST,
    INDEX,
    VERTEX,
    INDIRECT,
    UNDEFINED
};

template<typename T>
class ArrakisBuffer : public ArrakisFrameGraphResource
{
public:
    using type = T;
    
    ArrakisBuffer()
     : mSize(0),
       mType(ArrakisBufferType::UNDEFINED),
       mDescriptorCount(0),
       ArrakisFrameGraphResource(sizeof(T))
    {
    }

    ArrakisBuffer(ArrakisBufferType& aType, const uint32_t aDescriptorIndex, const uint32_t& aBindingIndex)
     : mSize(0),
       mType(aType),
       mDescriptorIndex(aDescriptorIndex),
       mBindingIndex(aBindingIndex)
    {
    }

    void AddType(const T& aType)
    {
        mData = aType;
    }

    void UploadData();
    void DownloadData();

    //Size query and override is necessary
    const uint64_t& GetSize() const
    {
        return mSize;
    }

    void SetSize(uint64_t&& aSize) 
    {
        mSize = aSize;
    }

    //Type query and override is necessary
    const ArrakisBufferType& GetType() const
    {
        return mType;
    }
    
    void SetType(ArrakisBufferType&& aType)
    {
        mType = aType;
    }
    
private:
    T mData;

    uint64_t mSize;
    
    uint32_t mDescriptorCount;
    uint32_t mDescriptorIndex;
    uint32_t mBindingIndex;
    
    ArrakisBufferType mType;
};