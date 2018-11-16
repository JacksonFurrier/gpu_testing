#include "Core/Public/FileIO/OmeTiffReader.h"

#include "Core/Public/FileIO/OmeTiffFormat.h"

using namespace OmeTiffFormat;

OmeTiffReader::OmeTiffReader(std::ifstream&& aInput) : mInput(std::move(aInput)) {
    OmeTiffHeader vHeader = ReadHeader(mInput);
    uint32_t vOffset = vHeader.mOffsetOfFirstIFD;
    while (vOffset > 0) {
        IFD vIFD = ReadIFD(mInput, vHeader.mByteOrder, vOffset);
        vOffset = vIFD.mOffset;
    }
}

VolumeReader::DimVec OmeTiffReader::dim() {
    return DimVec(0);
}

VolumeReader::SizeVec OmeTiffReader::voxelSize() {
    return SizeVec(1);
}
