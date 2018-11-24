#pragma once

#include "Core/Public/FileIO/OmeByteVector.h"
#include "Core/Public/FileIO/OmeStream.h"

class OmeBitStream final : public OmeStream<uint8_t>
{
  public:
    OmeBitStream(OmeByteVector&& aBytes);

    bool Next() override;
    const uint8_t& Get() const override;

  protected:
    OmeByteVector mBytes;

  private:
    size_t mIndex = 0;
    uint8_t mCurrent;
};
