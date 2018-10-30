#pragma once
#include "RHI/export.h"

class ARRAKIS_RHI_EXPORT FrameGraphResource
{
  public:
    FrameGraphResource();
    FrameGraphResource(const unsigned int& aSize);

    FrameGraphResource* mNext;
    FrameGraphResource* mPrev;
    const unsigned int mAlignment;  //dont care if its 32 or 64 bits

    virtual ~FrameGraphResource() = default;

  private:
};