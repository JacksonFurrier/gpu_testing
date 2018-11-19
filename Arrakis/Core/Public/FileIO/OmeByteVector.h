#pragma once

#include <iostream>
#include <limits>
#include <type_traits>
#include <vector>

class OmeByteVector
{
  public:
    OmeByteVector(std::istream& aStream, const uint64_t aOffset, const size_t aCacheSize,
                  const size_t aDataSize);

    uint8_t operator[](const size_t aIndex);

    size_t size() const noexcept { return mDataSize; }

  private:
    static constexpr size_t sInvalidCache = std::numeric_limits<size_t>::max();
    std::istream& mStream;
    const uint64_t mOffset;
    const size_t mCacheSize;
    const size_t mDataSize;

    size_t mCacheIndex = sInvalidCache;
    size_t mCachedSize = 0;
    std::vector<uint8_t> mCache;

    void Cache(const size_t aOffset);
};

template <typename Type, typename = std::enable_if_t<std::is_integral<Type>::value>>
class OmeVector
{
  public:
    OmeVector(std::istream& aStream, const uint64_t aOffset, const size_t aCacheSize,
              const size_t aStorageSize, const size_t aDataCount, bool aBigEndian)
      : mVector(aStream, aOffset, aCacheSize, aDataCount * aStorageSize),
        mBigEndian(aBigEndian),
        mStorageSize(aStorageSize),
        mSize(aDataCount) {}

    Type operator[](const size_t aIndex) {
        Type vRet = 0;
        for (uint32_t i = 0; i < mStorageSize; ++i) {
            size_t vIndex = aIndex * mStorageSize + i;
            const uint8_t vByte = mVector[vIndex];
            vRet = !mBigEndian ? (vRet << 8) + vByte : vRet + (vByte << (i * 8));
        }
        return vRet;
    }

    size_t size() const noexcept { return mSize; }

  private:
    OmeByteVector mVector;
    const bool mBigEndian;
    const size_t mStorageSize;
    const size_t mSize;
};

using OmeUint8Vec = OmeVector<uint8_t>;
using OmeInt8Vec = OmeVector<int8_t>;
using OmeUint16Vec = OmeVector<uint16_t>;
using OmeInt16Vec = OmeVector<int16_t>;
using OmeUint32Vec = OmeVector<uint32_t>;
using OmeInt32Vec = OmeVector<int32_t>;
using OmeUint64Vec = OmeVector<uint64_t>;
using OmeInt64Vec = OmeVector<int64_t>;
