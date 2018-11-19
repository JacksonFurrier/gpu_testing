#include "Core/Public/FileIO/OmeByteVector.h"

#include <algorithm>
#include <cstdio>
// #include <fstream>

OmeByteVector::OmeByteVector(std::istream& aStream, uint64_t aOffset, const size_t aCacheSize,
                             const size_t aDataSize)
  : mStream(aStream), mOffset(aOffset), mCacheSize(aCacheSize), mDataSize(aDataSize) {
    mCache.resize(mCacheSize);
}

void OmeByteVector::Cache(const size_t aIndex) {
    if (mCacheIndex != sInvalidCache && aIndex >= mCacheIndex && aIndex < mCacheIndex + mCachedSize)
        return;
    mStream.seekg(aIndex + mOffset);
    mCachedSize = std::min(mCacheSize, mDataSize - aIndex);
    mCacheIndex = aIndex;
    mStream.read(reinterpret_cast<char*>(mCache.data()), mCachedSize);
}

uint8_t OmeByteVector::operator[](const size_t aIndex) {
    Cache(aIndex);
    return mCache[aIndex - mCacheIndex];
}
