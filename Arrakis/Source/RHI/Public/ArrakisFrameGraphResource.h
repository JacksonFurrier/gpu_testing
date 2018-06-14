#pragma once
#include <arrakisrhi_export.h>

class ARRAKISRHI_EXPORT ArrakisFrameGraphResource
{
public:    
    ArrakisFrameGraphResource();
    ArrakisFrameGraphResource(const unsigned int& aSize);
              
    ArrakisFrameGraphResource* mNext;
    ArrakisFrameGraphResource* mPrev;
    const unsigned int mAlignment; //dont care if its 32 or 64 bits    

    virtual ~ArrakisFrameGraphResource() = default;
private:

};