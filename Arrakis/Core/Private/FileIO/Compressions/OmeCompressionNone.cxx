#include "Core/Public/FileIO/Compressions/OmeCompressionNone.h"

OmeCompressionNone::OmeCompressionNone(UniquePtr<OmeStream<uint8_t>>&& aStream)
  : OmeCompression(std::move(aStream)) {
}

bool OmeCompressionNone::Next() {
    return mStream->Next();
}

const uint8_t& OmeCompressionNone::Get() const {
    return mStream->Get();
}
