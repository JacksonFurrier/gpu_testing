#include "Core/Public/FileIO/OmeBitStream.h"

OmeBitStream::OmeBitStream(OmeByteVector&& aBytes) : mBytes(std::move(aBytes)) {
}

bool OmeBitStream::Next() {
    if (mIndex >= mBytes.size())
        return false;
    mCurrent = mBytes[mIndex++];
    return true;
}

const uint8_t& OmeBitStream::Get() const {
    return mCurrent;
}
