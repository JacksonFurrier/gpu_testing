#pragma once

#include "Core/Public/FileIO/OmeByteVector.h"

class OmeBitStream
{
  public:
    OmeBitStream(OmeByteVector&& aBytes);

    virtual ~OmeBitStream() = default;

  protected:
    OmeByteVector mBytes;

  private:
};
