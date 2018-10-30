#include "RHI/Public/FrameGraphResource.h"

FrameGraphResource::FrameGraphResource()
  : mNext(nullptr), mPrev(nullptr), mAlignment(0){};

FrameGraphResource::FrameGraphResource(const unsigned int& aSize)
  : mNext(nullptr), mPrev(nullptr), mAlignment(aSize){};