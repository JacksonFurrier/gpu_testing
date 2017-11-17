#pragma once
#include "ArrakisFrameGraphMutableResource.h"

template< typename T >
class ArrakisBuffer : public ArrakisFrameGraphResource
{
public:
    using tDataType = T;

    ArrakisBuffer();
    
    void AddType(const T& aType)
    {
        mData = aType;
    }

    void UploadData();
    void DownloadData();


private:
    T mData;
};

template <typename T>
ArrakisBuffer<T>::ArrakisBuffer() 
 : ArrakisFrameGraphResource(sizeof(T))
{
}
