#include "Core/Public/FileIO/OmeTiffReader.h"

#include "Core/Public/FileIO/OmeTiffFormat.h"

using namespace OmeTiffFormat;

OmeTiffReader::OmeTiffReader(std::ifstream&& aInput) : mInput(std::move(aInput)) {
    OmeTiffHeader vHeader = ReadHeader(mInput);
    uint64_t vOffset = vHeader.mOffsetOfFirstIFD;
    while (vOffset > 0) {
        IFD vIFD = IFD::ReadIFD(mInput, vHeader, vOffset);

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
        const std::string vDescription = vIFD.GetImageDescription(mInput);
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
    return DimVec(0);
}

VolumeReader::SizeVec OmeTiffReader::voxelSize() {
    return SizeVec(1);
}
