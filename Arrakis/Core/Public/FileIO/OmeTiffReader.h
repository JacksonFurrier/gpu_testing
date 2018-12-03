#pragma once

/*
 * TODO test the following
 * + Endianness
 * + Reading on OmeVector, where the data is not pointed to
 * + Are all fields working?
 * + Are unkwown fields skipped properly?
 * + Are undefined fields skipped properly?
 * + Planar configuration
 * + Non-whole byte data
 * 
 * TODO add better error handling
 */

#include "VolumeReader.h"

#include <fstream>
#include <string>
#include <vector>

#include "Core/Public/FileIO/OmeTiffFormat.h"

class OmeTiffReader final : public VolumeReader
{
  public:
    // struct Slice
    // {
    //     DimVec mIndex;
    //     size_t mIndexC;
    //     size_t mIndexT;

    //     size_t mImageLength;
    //     size_t mImageWidth;
    //     // OmeTiffFormat::Rational mXRes;
    //     // OmeTiffFormat::Rational mYRes;

    //     // std::vector<uint64_t> mBitsPerSample;
    //     // std::vector<OmeTiffFormat::ExtraSamples> mExtraSamples;
    // };

    OmeTiffReader(std::ifstream&& aInput);

    DimVec dim() override;
    SizeVec voxelSize() override;

    bool HasSlice() const override;
    Slice GetSlice() override;

  protected:
  private:
    static constexpr uint32_t sDefault = std::numeric_limits<int>::max();  //use int because of atoi
    struct TiffData
    {
        uint32_t mIFD;
        uint32_t mFirstZ;
        uint32_t mFirstT;
        uint32_t mFirstC;
        uint32_t mPlaneCount;
    };
    struct OmeXmlData
    {
        SizeVec mSize;
        DimVec mDim;
        uint32_t mDimC;
        uint32_t mDimT;
        std::string mPixelType;
        std::string mDimensionOrder;
        bool mBigEndian;
        std::vector<TiffData> mTiffData;
    };

    std::ifstream mInput;
    OmeXmlData mXmlData;
    OmeTiffFormat::OmeTiffHeader mHeader;
    uint64_t mOffset;
    uint32_t mTiffDataIndex = 0;
    uint32_t mIFDIndex = 0;

    bool ProcessXmlData(const std::string& aString);

    OmeTiffFormat::IFD mCurrentIFD;
    std::string mDescription;
    OmeTiffFormat::PhotonmetricInterpretation mPhotonmetricInterpolation;
    std::string mSoftware;
    std::string mDateTime;

    void SkipUnused();
};
