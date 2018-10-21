#pragma once

#include "RHI/Public/ArrakisBuffer.h"
#include "RHI/Public/ArrakisDescriptorSet.h"

class ArrakisDescriptorWrite
{
  public:
    virtual void Add(const ArrakisDescriptorSet* aDescSet, const ArrakisBuffer* aBuffer) = 0;
    virtual void Write() const = 0;
    virtual void Clear() = 0;

    virtual ~ArrakisDescriptorWrite() = default;

  private:
};