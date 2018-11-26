#include "Core/Public/FileIO/OmeTiffReader.h"

#include <regex>

#include "Core/Public/FileIO/OmeTiffFormat.h"

using namespace OmeTiffFormat;

OmeTiffReader::OmeTiffReader(std::ifstream&& aInput) : mInput(std::move(aInput)) {
    OmeTiffHeader vHeader = ReadHeader(mInput);
    uint64_t vOffset = vHeader.mOffsetOfFirstIFD;
    while (vOffset > 0) {
        IFD vIFD = IFD::ReadIFD(mInput, vHeader, vOffset);
        const std::string vDescription = vIFD.GetImageDescription(mInput);
        if (!ProcessXmlData(vDescription)) {
            break;
        }

        PhotonmetricInterpretation vPI = vIFD.GetPhotonmetricInterpretation(mInput);
        Compression vComp = vIFD.GetCompression(mInput);
        assert(vComp == NONE);
        uint64_t vILength = vIFD.GetImageLength(mInput);
        uint64_t vImageWidth = vIFD.GetImageWidth(mInput);
        ResolutionUnit vResUnit = vIFD.GetResolutionUnit(mInput);
        Rational vXRes = vIFD.GetXResolution(mInput);
        Rational vYRes = vIFD.GetYResolution(mInput);
        uint64_t vRowsPerStrip = vIFD.GetRowsPerStrip(mInput);
        auto vStripOffsets = vIFD.GetStripOffsets(mInput);
        auto vStripByteCounts = vIFD.GetStripByteCounts(mInput);
        const auto vSoftware = vIFD.GetSoftware(mInput);
        const auto vDateTime = vIFD.GetDateTime(mInput);
        uint16_t vSamplePerPixel =
          vIFD.HasField(SAMPLESPERPIXEL) ? vIFD.GetSamplesPerPixel(mInput) : 0;
        std::vector<uint64_t> vBitsPerSample = vIFD.GetBitsPerSample(mInput);
        const auto vExtraSamples = vIFD.GetExtraSampleData(mInput);
        std::vector<uint64_t> vStripOffsets2;
        for (uint32_t i = 0; i < vStripOffsets.size(); ++i) {
            vStripOffsets2.push_back(vStripOffsets[i]);
        }
        std::vector<uint64_t> vStripByteCounts2;
        for (uint32_t i = 0; i < vStripByteCounts.size(); ++i) {
            vStripByteCounts2.push_back(vStripByteCounts[i]);
        }
        auto vComponents = vIFD.GetComponentStream<uint32_t>(mInput);
        uint32_t vNum = 0;
        while (vComponents.Next()) {
            vNum++;
        }
        vOffset = vIFD.getNext();
    }
}

VolumeReader::DimVec OmeTiffReader::dim() {
    return mXmlData.mDim;
}

VolumeReader::SizeVec OmeTiffReader::voxelSize() {
    return SizeVec(1);
}

// Really simple xml reader to extract important data
bool OmeTiffReader::ProcessXmlData(const std::string& aString) {
    // std::regex vCommentRe("<!--(.*)-->");
    std::smatch vBaseMatch;
    bool vRet = true;
    const auto extract = [&](const std::string& aRe, uint32_t aMatchIndex, bool aRequired = false,
                             const std::string& aDefault = "") -> std::string {
        std::regex vRe(aRe);
        if (std::regex_search(aString, vBaseMatch, vRe)) {
            return vBaseMatch[aMatchIndex];
        }
        else {
            assert(!aRequired);
            return aDefault;
        }
    };
    mXmlData.mDim.x = std::atoi(extract("SizeX=\"([0-9]+)\"", 1, true).c_str());
    mXmlData.mDim.y = std::atoi(extract("SizeY=\"([0-9]+)\"", 1, true).c_str());
    mXmlData.mDim.z = std::atoi(extract("SizeZ=\"([0-9]+)\"", 1, true).c_str());
    mXmlData.mDimC = std::atoi(extract("SizeC=\"([0-9]+)\"", 1, false, "1").c_str());
    mXmlData.mDimT = std::atoi(extract("SizeT=\"([0-9]+)\"", 1, false, "1").c_str());
    mXmlData.mPixelType = extract("PixelType=\"([0-9a-zA-Z]+)\"", 1, true);
    mXmlData.mDimensionOrder = extract("DimensionOrder=\"([A-Z]+)\"", 1, true);
    mXmlData.mBigEndian = extract("BigEndian=\"(true|false)\"", 1, true) == "true";
    // uint32_t mXmlData.mFirstZ = extract("", 1, false, "0");
    // uint32_t mXmlData.mFirstT = extract("", 1, false, "0");
    // uint32_t mXmlData.mFirstC = extract("", 1, false, "0");

    std::regex vTiffDataRe("<TiffData(.*)(\\/)?>");
    std::cout << aString << std::endl;
    std::string::const_iterator vSearchStart(aString.cbegin());
    while (std::regex_search(vSearchStart, aString.cend(), vBaseMatch, vTiffDataRe)) {
        // std::cout << "fsdlkmlfsd: " << vBaseMatch[1] << std::endl;
        // TODO list the TiffData elements
        vSearchStart += vBaseMatch.position() + vBaseMatch.length();
    }

    std::sort(std::begin(mXmlData.mTiffData), std::end(mXmlData.mTiffData),
              [](const TiffData& lhs, const TiffData& rhs) { return lhs.mIFD < rhs.mIFD; });
    return vRet;
}
