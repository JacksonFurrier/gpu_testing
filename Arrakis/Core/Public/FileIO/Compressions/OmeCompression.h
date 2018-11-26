#pragma once

#include "Core/Public/FileIO/OmeStream.h"
#include "Core/Public/UniquePtr.h"

class OmeCompression : public OmeStream<uint8_t>
{
  public:
    OmeCompression(UniquePtr<OmeStream<uint8_t>>&& aStream);

    // bool Next() override;
    // const uint8_t& Get() const override;

  protected:
    UniquePtr<OmeStream<uint8_t>> mStream;

  private:
};
