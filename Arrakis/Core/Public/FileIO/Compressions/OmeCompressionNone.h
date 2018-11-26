#pragma once

#include "Core/Public/FileIO/Compressions/OmeCompression.h"

/*
 * This class does not do compression
 * If the bit-order has to be reversed, it should happend in this class
 */

class OmeCompressionNone final : public OmeCompression
{
  public:
    OmeCompressionNone(UniquePtr<OmeStream<uint8_t>>&& aStream);

    bool Next() override;
    const uint8_t& Get() const override;

  protected:
  private:
};
