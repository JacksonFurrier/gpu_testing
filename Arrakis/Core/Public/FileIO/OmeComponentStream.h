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
                       const bool aBigEndian, bool aBirOrderHightToLow)
      : mBitsCounts(aBitsCounts),
        mSingleStream(std::move(aSingleStream)),
        mRowLength(aRowLength),
        mBigEndian(aBigEndian),
        mBitOrderHighToLow(aBirOrderHightToLow),
        mCurrent(aBitsCounts.size()) {}
    OmeComponentStream(const std::vector<uint64_t>& aBitsCounts,
                       std::vector<UniquePtr<OmeCompression>>&& aStreams, const size_t aRowLength,
                       const bool aBigEndian, bool aBirOrderHightToLow)
      : mBitsCounts(aBitsCounts),
        mStreams(std::move(aStreams)),
        mStreamOffsets(mStreams.size(), 0),
        mRowLength(aRowLength),
        mBigEndian(aBigEndian),
        mBitOrderHighToLow(aBirOrderHightToLow),
        mCurrent(aBitsCounts.size()) {}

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

    Type GetMaxValue(const uint32_t aComponentIndex) const {
        return (static_cast<Type>(1) << mBitsCounts[aComponentIndex]) - 1;
    }

  private:
    const std::vector<uint64_t> mBitsCounts;
    UniquePtr<OmeCompression> mSingleStream = nullptr;
    uint8_t mSingleBitOffset = 0;
    std::vector<UniquePtr<OmeCompression>> mStreams;
    std::vector<uint8_t> mStreamOffsets;
    const size_t mRowLength;
    const bool mBigEndian;
    size_t mIndex = 0;
    bool mBitOrderHighToLow;

    std::vector<Type> mCurrent;

    // https://stackoverflow.com/questions/2602823/in-c-c-whats-the-simplest-way-to-reverse-the-order-of-bits-in-a-byte
    // TODO generate lookup table using this
    constexpr uint8_t reverse_byte(uint8_t a) {
        return ((a & 0x1) << 7) | ((a & 0x2) << 5) | ((a & 0x4) << 3) | ((a & 0x8) << 1)
               | ((a & 0x10) >> 1) | ((a & 0x20) >> 3) | ((a & 0x40) >> 5) | ((a & 0x80) >> 7);
    }

    bool Read(OmeCompression& aStream, uint32_t aComponentIndex, uint8_t& aBitOffset) {
        // return false;
        const uint32_t vBitCount = static_cast<uint32_t>(mBitsCounts[aComponentIndex]);
        constexpr uint32_t vTypeBitCount = sizeof(Type) * 8;
        assert(vTypeBitCount >= vBitCount);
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
            assert(mBitOrderHighToLow || vBitCount == 1);
            if (!mBitOrderHighToLow)
                vData = reverse_byte(vData);
            vData = ((vData >> (8 - aBitOffset - vProcessedBits)) & ((1 << vProcessedBits) - 1));
            if (mBigEndian) {
                mCurrent[aComponentIndex] = (mCurrent[aComponentIndex] << vProcessedBits) | vData;
            }
            else {
                mCurrent[aComponentIndex] = mCurrent[aComponentIndex] | (vData << vBit);
            }
            vBit += vProcessedBits;
            aBitOffset = (vProcessedBits + aBitOffset) % 8;
        }
        mIndex++;
        if (mIndex % mRowLength == 0)
            BindToByte();
        // mCurrent[aComponentIndex] = mCurrent[aComponentIndex] & (255 << 8);
        // mCurrent[aComponentIndex] &= 0b1111'1111'1000'0001;
        // std::cout << mCurrent[aComponentIndex] << " "
        //           << (mCurrent[aComponentIndex] & 0b0000'0001'0000'0000) << " "
        //           << (mCurrent[aComponentIndex] & 0b0000'0000'0000'0001) << " "
        //           << (mCurrent[aComponentIndex] & 0b0000'0001'0000'0001) << std::endl;
        // mCurrent[aComponentIndex] &= 0b0000'0010'0000'0000;
        // mCurrent[aComponentIndex] = 0b0000'0001'0000'0000;
        // mCurrent[aComponentIndex] <<= 6;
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
