#include "RHI/Public/ArrakisFrameGraphResource.h"

ArrakisFrameGraphResource::ArrakisFrameGraphResource()
  : mNext(nullptr), mPrev(nullptr), mAlignment(0){};

ArrakisFrameGraphResource::ArrakisFrameGraphResource(const unsigned int& aSize)
  : mNext(nullptr), mPrev(nullptr), mAlignment(aSize){};