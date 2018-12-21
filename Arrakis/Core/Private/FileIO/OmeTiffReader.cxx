#include "Core/Public/FileIO/OmeTiffReader.h"

#include <regex>

using namespace OmeTiffFormat;

OmeTiffReader::OmeTiffReader(std::ifstream&& aInput) : mInput(std::move(aInput)) {
    mHeader = ReadHeader(mInput);
    mOffset = mHeader.mOffsetOfFirstIFD;
    // while (vOffset > 0) {
    mCurrentIFD = IFD::ReadIFD(mInput, mHeader, mOffset);
    mDescription = mCurrentIFD.GetImageDescription(mInput);
    assert(ProcessXmlData(mDescription));
    if (mXmlData.mDim.x == 0) {
        mXmlData.mDim.x = mCurrentIFD.GetImageWidth(mInput);
        mXmlData.mDim.y = mCurrentIFD.GetImageLength(mInput);
    }

    mPhotonmetricInterpolation = mCurrentIFD.GetPhotonmetricInterpretation(mInput);
    // Compression vComp = mCurrentIFD.GetCompression(mInput);
    // assert(vComp == NONE);
    // uint64_t vILength = mCurrentIFD.GetImageLength(mInput);
    // uint64_t vImageWidth = mCurrentIFD.GetImageWidth(mInput);
    // ResolutionUnit vResUnit = mCurrentIFD.GetResolutionUnit(mInput);
    // Rational vXRes = mCurrentIFD.GetXResolution(mInput);
    // Rational vYRes = mCurrentIFD.GetYResolution(mInput);
    // uint64_t vRowsPerStrip = mCurrentIFD.GetRowsPerStrip(mInput);
    // auto vStripOffsets = mCurrentIFD.GetStripOffsets(mInput);
    // auto vStripByteCounts = mCurrentIFD.GetStripByteCounts(mInput);
    mSoftware = mCurrentIFD.GetSoftware(mInput);
    mDateTime = mCurrentIFD.GetDateTime(mInput);
    // uint16_t vSamplePerPixel =
    //   mCurrentIFD.HasField(SAMPLESPERPIXEL) ? mCurrentIFD.GetSamplesPerPixel(mInput) : 0;
    // std::vector<uint64_t> vBitsPerSample = mCurrentIFD.GetBitsPerSample(mInput);
    // const auto vExtraSamples = mCurrentIFD.GetExtraSampleData(mInput);
    // std::vector<uint64_t> vStripOffsets2;
    // for (uint32_t i = 0; i < vStripOffsets.size(); ++i) {
    //     vStripOffsets2.push_back(vStripOffsets[i]);
    // }
    // std::vector<uint64_t> vStripByteCounts2;
    // for (uint32_t i = 0; i < vStripByteCounts.size(); ++i) {
    //     vStripByteCounts2.push_back(vStripByteCounts[i]);
    // }
    // auto vComponents = mCurrentIFD.GetComponentStream<uint32_t>(mInput);
    // uint32_t vNum = 0;
    // while (vComponents.Next()) {
    //     vNum++;
    // }
    // vOffset = mCurrentIFD.getNext();
    // }
    SkipUnused();
}

VolumeReader::DimVec OmeTiffReader::dim() {
    return mXmlData.mDim;
}

VolumeReader::SizeVec OmeTiffReader::voxelSize() {
    return SizeVec(1);
}

bool OmeTiffReader::HasSlice() const {
    return mOffset != 0 && mTiffDataIndex < mXmlData.mTiffData.size();
}

VolumeReader::Slice OmeTiffReader::GetSlice() {
    Slice vRet;
    vRet.mImageLength = mCurrentIFD.GetImageLength(mInput);
    vRet.mImageWidth = mCurrentIFD.GetImageWidth(mInput);
    vRet.mIndex.x = 0;
    vRet.mIndex.y = 0;
    bool vSetZ = false;
    bool vSetC = false;
    bool vSetT = false;

    uint32_t vInd = mIFDIndex - mXmlData.mTiffData[mTiffDataIndex].mIFD;
    for (const auto& itr : mXmlData.mDimensionOrder) {
        switch (itr) {
            case 'X':
            case 'Y':
                break;
            case 'Z':
                vSetZ = true;
                vRet.mIndex.z =
                  (vInd % mXmlData.mDim.z) + mXmlData.mTiffData[mTiffDataIndex].mFirstZ;
                vInd /= mXmlData.mDim.z;
                break;
            case 'C':
                vSetC = true;
                vRet.mIndexC = (vInd % mXmlData.mDimC) + mXmlData.mTiffData[mTiffDataIndex].mFirstC;
                vInd /= mXmlData.mDimC;
                break;
            case 'T':
                vSetT = true;
                vRet.mIndexT = (vInd % mXmlData.mDimT) + mXmlData.mTiffData[mTiffDataIndex].mFirstT;
                vInd /= mXmlData.mDimT;
                break;
            default:
                assert(false);
        }
    }
    assert(vSetZ && vSetC && vSetT);
    if (mXmlData.mDimC == 1) {
        vRet.mColourMask = AML::vec<float, 4>(1, 1, 1, 1);
    }
    else if (mXmlData.mDimC <= 4) {
        vRet.mColourMask = AML::vec<float, 4>(0, 0, 0, 0);
        vRet.mColourMask[vRet.mIndexC] = 1;
    }
    else {
        vRet.mColourMask = AML::vec<float, 4>(0, 0, 0, 0);
        if (vRet.mIndexC < 4)
            vRet.mColourMask[vRet.mIndexC] = 1;
    }

    vRet.mStream = makeUnique<OmeRgbaStream<ColorBaseType>>(
      mCurrentIFD.GetComponentStream<ColorBaseType>(mInput), vRet.mIndex.z,
      mXmlData.mDimensionOrder, mXmlData.mDim.x, mXmlData.mDim.y, mPhotonmetricInterpolation);

    mOffset = mCurrentIFD.getNext();
    if (mOffset != 0) {
        mIFDIndex++;
        mCurrentIFD = IFD::ReadIFD(mInput, mHeader, mOffset);
    }
    SkipUnused();
    return vRet;
}

void OmeTiffReader::SkipUnused() {
    while (HasSlice() && mIFDIndex < mXmlData.mTiffData[mTiffDataIndex].mIFD)
        GetSlice();
    while (HasSlice()
           && mIFDIndex >= mXmlData.mTiffData[mTiffDataIndex].mIFD
                             + mXmlData.mTiffData[mTiffDataIndex].mPlaneCount)
        mTiffDataIndex++;
}

// Really simple xml reader to extract important data
bool OmeTiffReader::ProcessXmlData(const std::string& aString) {
    // std::regex vCommentRe("<!--(.*)-->");
    std::ofstream out("imagexmldata.html");
    out << aString << std::endl;
    std::smatch vBaseMatch;
    bool vRet = true;
    const auto extract = [&](const std::string& aStr, const std::string& aRe, uint32_t aMatchIndex,
                             bool aRequired = false,
                             const std::string& aDefault = "") -> std::string {
        std::regex vRe(aRe);
        if (std::regex_search(aStr, vBaseMatch, vRe)) {
            return vBaseMatch[aMatchIndex];
        }
        else {
            assert(!aRequired);
            return aDefault;
        }
    };
    mXmlData.mDim.x = std::atoi(extract(aString, "SizeX=\"([0-9]+)\"", 1, false, "0").c_str());
    mXmlData.mDim.y = std::atoi(extract(aString, "SizeY=\"([0-9]+)\"", 1, false, "0").c_str());
    mXmlData.mDim.z = std::atoi(extract(aString, "SizeZ=\"([0-9]+)\"", 1, false, "1").c_str());
    mXmlData.mDimC = std::atoi(extract(aString, "SizeC=\"([0-9]+)\"", 1, false, "1").c_str());
    mXmlData.mDimT = std::atoi(extract(aString, "SizeT=\"([0-9]+)\"", 1, false, "1").c_str());
    mXmlData.mPixelType = extract(aString, "PixelType=\"([0-9a-zA-Z]+)\"", 1, false, "missing");
    mXmlData.mDimensionOrder = extract(aString, "DimensionOrder=\"([A-Z]+)\"", 1, false, "XYZTC");
    mXmlData.mBigEndian =
      extract(aString, "BigEndian=\"(true|false)\"", 1, false, "true") == "true";
    assert(mXmlData.mDimensionOrder.length() >= 2
           && (mXmlData.mDimensionOrder.substr(0, 2) == "XY"
               || mXmlData.mDimensionOrder.substr(0, 2) == "YX"));
    // uint32_t mXmlData.mFirstZ = extract("", 1, false, "0");
    // uint32_t mXmlData.mFirstT = extract("", 1, false, "0");
    // uint32_t mXmlData.mFirstC = extract("", 1, false, "0");

    std::regex vTiffDataRe("<TiffData(.*)(\\/)?>");
    // std::regex vTiffDataIFDRe("<TiffData(.*)(\\/)?>");
    // std::cout << aString << std::endl;
    std::string::const_iterator vSearchStart(aString.cbegin());
    while (std::regex_search(vSearchStart, aString.cend(), vBaseMatch, vTiffDataRe)) {
        // std::cout << "fsdlkmlfsd: " << vBaseMatch[1] << std::endl;
        std::string vText = vBaseMatch[1];
        TiffData vTiffData;
        vTiffData.mIFD =
          std::atoi(extract(vText, "IFD=\"([0-9]+)\"", 1, false, std::to_string(sDefault)).c_str());
        vTiffData.mFirstZ = std::atoi(extract(vText, "FirstZ=\"([0-9]+)\"", 1, false, "0").c_str());
        vTiffData.mFirstT = std::atoi(extract(vText, "FirstT=\"([0-9]+)\"", 1, false, "0").c_str());
        vTiffData.mFirstC = std::atoi(extract(vText, "FirstC=\"([0-9]+)\"", 1, false, "0").c_str());
        vTiffData.mPlaneCount =
          std::atoi(extract(vText, "PlaneCount=\"([0-9]+)\"", 1, false,
                            vTiffData.mIFD == sDefault ? std::to_string(sDefault) : "1")
                      .c_str());
        if (vTiffData.mIFD == sDefault)
            vTiffData.mIFD = 0;
        mXmlData.mTiffData.push_back(vTiffData);
        vSearchStart += vBaseMatch.position() + vBaseMatch.length();
    }
    if (mXmlData.mTiffData.size() == 0) {
        mXmlData.mTiffData.push_back(TiffData{});
    }

    std::sort(std::begin(mXmlData.mTiffData), std::end(mXmlData.mTiffData),
              [](const TiffData& lhs, const TiffData& rhs) { return lhs.mIFD < rhs.mIFD; });
    return vRet;
}
