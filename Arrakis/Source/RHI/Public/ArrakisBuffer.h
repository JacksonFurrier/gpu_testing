#pragma once
#include "ArrakisFrameGraphMutableResource.h"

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

template< typename T, class TDerived >
class ArrakisBuffer : public ArrakisFrameGraphResource
{
public:
    using tDataType = T;

    ArrakisBuffer()
     : mSize(0),
       mType(ArrakisBufferType::UNDEFINED),
       mDescriptorCount(0),
       mBufferImpl(nullptr)
    {
    }

    ArraksiBuffer(ArrakisBufferType&& aType, const uint32_t aDescriptorIndex, const uint32_t& aBindingIndex, const TDerived* aDerived)
     : mSize(0),
       mType(aType),
       mDescriptorIndex(aDescriptorIndex)
       mBufferImpl(aDerived)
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
    uint32_t mSetIndex;
    uint32_t mBindingIndex;

    ArrakisBufferType mType;
    
    const TDerived* mBufferImpl;
};

template <typename T>
ArrakisBuffer<T>::ArrakisBuffer() 
 : ArrakisFrameGraphResource(sizeof(T))
{
}
