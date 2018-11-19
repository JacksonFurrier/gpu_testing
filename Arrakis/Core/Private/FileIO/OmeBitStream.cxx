#include "Core/Public/FileIO/OmeBitStream.h"

OmeBitStream::OmeBitStream(OmeByteVector&& aBytes) : mBytes(std::move(aBytes)) {
}
