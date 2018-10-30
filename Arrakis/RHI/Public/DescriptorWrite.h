#pragma once

#include "RHI/Public/Buffer.h"
#include "RHI/Public/DescriptorSet.h"

class DescriptorWrite
{
  public:
    virtual void Add(const DescriptorSet* aDescSet, const Buffer* aBuffer) = 0;
    virtual void Write() const = 0;
    virtual void Clear() = 0;

    virtual ~DescriptorWrite() = default;

  private:
};