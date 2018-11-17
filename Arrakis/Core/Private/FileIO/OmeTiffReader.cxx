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
        uint64_t vILength = vIFD.GetImageLength(mInput);
        uint64_t vImageWidth = vIFD.GetImageWidth(mInput);
        ResolutionUnit vResUnit = vIFD.GetResolutionUnit(mInput);
        Rational vXRes = vIFD.GetXResolution(mInput);
        Rational vYRes = vIFD.GetYResolution(mInput);
        uint64_t vRowsPerStrip = vIFD.GetRowsPerStrip(mInput);
        const auto vStripOffsets = vIFD.GetStripOffsets(mInput);
        const auto vStripByteCounts = vIFD.GetStripByteCounts(mInput);
        const auto vSoftware = vIFD.GetSoftware(mInput);
        const auto vDateTime = vIFD.GetDateTime(mInput);
        uint16_t vSamplePerPixel =
          vIFD.HasField(SAMPLESPERPIXEL) ? vIFD.GetSamplesPerPixel(mInput) : 0;
        std::vector<uint16_t> vBitsPerSample(vSamplePerPixel);
        for (uint32_t i = 0; i < vSamplePerPixel; ++i) {
            vBitsPerSample[i] = vIFD.GetBitsPerSample(mInput, i);
        }
        const auto vExtraSamples = vIFD.GetExtraSampleData(mInput);
        vOffset = vIFD.getNext();
    }
}

VolumeReader::DimVec OmeTiffReader::dim() {
    return DimVec(0);
}

VolumeReader::SizeVec OmeTiffReader::voxelSize() {
    return SizeVec(1);
}
