#pragma once

#include <vector>

#include "Core/Public/FileIO/Compressions/OmeCompression.h"
#include "Core/Public/FileIO/OmeBitStream.h"
#include "Core/Public/FileIO/OmeByteVector.h"
#include "Core/Public/FileIO/OmeStream.h"
#include "Core/Public/UniquePtr.h"

// Type is the storage type of a component
// The data from the file is converted to Type by bit-shifting
template <typename Type, typename = std::enable_if_t<std::is_integral<Type>::value>>
class OmeComponentStream final : OmeStream<std::vector<Type>>
{
  public:
    OmeComponentStream(const std::vector<uint64_t>& aBitsCounts,
                       UniquePtr<OmeCompression>&& aSingleStream, const size_t aRowLength,
                       const bool aBigEndian)
      : mBitsCounts(aBitsCounts),
        mSingleStream(std::move(aSingleStream)),
        mCurrent(aBitsCounts.size()),
        mRowLength(aRowLength),
        mBigEndian(aBigEndian) {}
    OmeComponentStream(const std::vector<uint64_t>& aBitsCounts,
                       std::vector<UniquePtr<OmeCompression>>&& aStreams, const size_t aRowLength,
                       const bool aBigEndian)
      : mBitsCounts(aBitsCounts),
        mStreams(std::move(aStreams)),
        mStreamOffsets(mStreams.size(), 0),
        mCurrent(aBitsCounts.size()),
        mRowLength(aRowLength),
        mBigEndian(aBigEndian) {}

    // template <typename Type, typename = std::enable_if_t<std::is_integral<Type>::value>>
    // Type Get(uint32_t aComponentIndex) {}

    bool Next() override {
        if (mSingleStream != nullptr) {
            for (uint32_t i = 0; i < mCurrent.size(); ++i) {
                if (!Read(*mSingleStream, i, mSingleBitOffset))
                    return false;
            }
            return true;
        }
        else {
            for (uint32_t i = 0; i < mCurrent.size(); ++i) {
                if (!Read(*mStreams[i], i, mStreamOffsets[i]))
                    return false;
            }
            return true;
        }
    }
    const std::vector<Type>& Get() const override { return mCurrent; }

  private:
    const std::vector<uint64_t> mBitsCounts;
    UniquePtr<OmeCompression> mSingleStream = nullptr;
    uint8_t mSingleBitOffset = 0;
    std::vector<UniquePtr<OmeCompression>> mStreams;
    std::vector<uint8_t> mStreamOffsets;
    const size_t mRowLength;
    const bool mBigEndian;
    size_t mIndex = 0;

    std::vector<Type> mCurrent;

    bool Read(OmeCompression& aStream, uint32_t aComponentIndex, uint8_t& aBitOffset) {
        // return false;
        const uint32_t vBitCount = static_cast<uint32_t>(mBitsCounts[aComponentIndex]);
        uint32_t vBit = 0;
        mCurrent[aComponentIndex] = 0;
        while (vBit < vBitCount) {
            if (aBitOffset == 0) {
                if (!aStream.Next())
                    return false;
            }
            uint8_t vProcessedBits =
              std::min(static_cast<uint32_t>(8 - aBitOffset), vBitCount - vBit);
            uint8_t vData = aStream.Get();
            vData = ((vData >> aBitOffset) & ((1 << vProcessedBits) - 1));
            if (mBigEndian) {
                mCurrent[aComponentIndex] = (mCurrent[aComponentIndex] << vProcessedBits) + vData;
            }
            else {
                mCurrent[aComponentIndex] = mCurrent[aComponentIndex] + (vData << vBit);
            }
            vBit += vProcessedBits;
            aBitOffset = (vProcessedBits + aBitOffset) % 8;
        }
        mIndex++;
        if (mIndex % mRowLength == 0)
            BindToByte();
        return true;
    }

    // This needs to be called after every row
    // It discards the end of the currently read byte (in case not the whole byte was used)
    void BindToByte() {
        mSingleBitOffset = 0;
        for (auto& itr : mStreamOffsets) {
            itr = 0;
        }
    }
};
