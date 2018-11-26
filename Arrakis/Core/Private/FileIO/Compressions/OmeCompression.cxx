#include "Core/Public/FileIO/Compressions/OmeCompression.h"

OmeCompression::OmeCompression(UniquePtr<OmeStream<uint8_t>>&& aStream)
  : mStream(std::move(aStream)) {
}
