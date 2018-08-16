#pragma once

#include "ArrakisBuffer.h"
#include "ArrakisDescriptorSet.h"

class ArrakisDescriptorWrite
{
  public:
    virtual void Add(const ArrakisDescriptorSet* aDescSet, const ArrakisBuffer* aBuffer) = 0;
    virtual void Write() const = 0;
    virtual void Clear() = 0;

  private:
};