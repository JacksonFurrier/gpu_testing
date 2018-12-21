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
 * 
 * TODO handle FillOrder: page 32 in the specification
 * TODO handle GrayresponseCurve: page 33
 * 
 * TODO implement and test palette colour type images
 * TODO implement and test alpha as extra sample
 * TODO implement and test loading images with higher bitcount than the size of the base colour type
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
        uint32_t mIFD = 0;
        uint32_t mFirstZ = 0;
        uint32_t mFirstT = 0;
        uint32_t mFirstC = 0;
        uint32_t mPlaneCount = sDefault;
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

    template <typename BaseType>
    class OmeRgbaStream final : public RgbaStream<BaseType>
    {
      public:
        OmeRgbaStream(OmeComponentStream<BaseType>&& aStream, const size_t aZPos,
                      const std::string& aDimensionOrder, const size_t aXSize, const size_t aYSize,
                      const OmeTiffFormat::PhotonmetricInterpretation aPhotonmetricInterpolation)
          : mStream(std::move(aStream)),
            mZPos(aZPos),
            mDimensionOrder(aDimensionOrder),
            mXSize(aXSize),
            mYSize(aYSize),
            mPhotonmetricInterpolation(aPhotonmetricInterpolation) {}

        bool Next() override {
            mIndex++;
            return mStream.Next();
        }
        AML::vec<BaseType, 4> Get() const override {
            const auto& vVal = mStream.Get();
            AML::vec<BaseType, 4> vRet;
            switch (mPhotonmetricInterpolation) {
                case WHITEISZERO:
                    vRet[0] = vRet[1] = vRet[2] = vRet[3] = GetMaxValue(0) - vVal[0];
                    break;
                case BLACKISZERO:
                    vRet[0] = vRet[1] = vRet[2] = vRet[3] = vVal[0];
                    break;
                case PALETTECOLOR:
                    // TODO implement this
                    assert(false);
                    break;
                case RGB:
                    vRet[0] = vVal[0];
                    vRet[1] = vVal[1];
                    vRet[2] = vVal[2];
                    vRet[3] = 1;
                    break;
                case TRANSPARENCYMASK:
                    vRet[3] = vVal[0];
                    break;
            }
            return vRet;
        }
        AML::vec<BaseType, 4> GetMaxValues() const noexcept override {
            AML::vec<BaseType, 4> vRet;
            switch (mPhotonmetricInterpolation) {
                case WHITEISZERO:
                case BLACKISZERO:
                    vRet[0] = vRet[1] = vRet[2] = GetMaxValue(0);
                    break;
                case PALETTECOLOR:
                    // TODO implement this
                    assert(false);
                    break;
                case RGB:
                    vRet[0] = GetMaxValue(0);
                    vRet[1] = GetMaxValue(1);
                    vRet[2] = GetMaxValue(2);
                    break;
                case TRANSPARENCYMASK:
                    vRet[3] = GetMaxValue(0);
                    break;
            }
            return vRet;
        }
        DimVec GetCurrentPosition() const noexcept override {
            size_t vInd = mIndex - 1;
            size_t x, y;
            bool vSetX = false;
            bool vSetY = false;
            // This is quite unneccessary, could be done better
            for (const auto& itr : mDimensionOrder) {
                switch (itr) {
                    case 'X':
                        vSetX = true;
                        x = vInd % mXSize;
                        vInd /= mXSize;
                        break;
                    case 'Y':
                        vSetY = true;
                        y = vInd % mYSize;
                        vInd /= mYSize;
                        break;
                    case 'Z':
                    case 'C':
                    case 'T':
                        break;
                    default:
                        assert(false);
                }
            }
            assert(vSetX && vSetY);
            return DimVec(x, y, mZPos);
        }

        BaseType GetMaxValue(const uint32_t aComponentIndex) const override {
            return mStream.GetMaxValue(aComponentIndex);
        }

      protected:
      private:
        OmeComponentStream<BaseType> mStream;
        size_t mIndex = 0;
        const size_t mZPos;
        const std::string mDimensionOrder;
        const size_t mXSize;
        const size_t mYSize;
        const OmeTiffFormat::PhotonmetricInterpretation mPhotonmetricInterpolation;
    };
};
