#pragma once

#include "Core/Public/FileIO/OmeByteVector.h"

template <typename Type>
class OmeStream
{
  public:
    OmeStream() = default;
    virtual ~OmeStream() = default;

    // goes to next item in the stream
    // return true if there is a next item
    virtual bool Next() = 0;
    virtual const Type& Get() const = 0;

  protected:
  private:
};
