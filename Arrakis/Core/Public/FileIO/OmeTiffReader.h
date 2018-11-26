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

class OmeTiffReader final : public VolumeReader
{
  public:
    OmeTiffReader(std::ifstream&& aInput);

    DimVec dim() override;
    SizeVec voxelSize() override;

  protected:
  private:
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

    bool ProcessXmlData(const std::string& aString);
};
