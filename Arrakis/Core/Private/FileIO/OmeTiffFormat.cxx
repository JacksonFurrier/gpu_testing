#include "Core/Public/FileIO/OmeTiffFormat.h"

#include <cassert>
#include <limits>

#include "Core/Public/FileIO/Compressions/OmeCompressionNone.h"

namespace OmeTiffFormat
{
uint64_t ReadInt(std::istream& aIn, const OmeTiffByteOrder aOrder, uint8_t aLength) {
    //TODO test this
    uint64_t vRet = 0;
    uint8_t vByte = 0;
    for (uint8_t i = 0; i < aLength; ++i) {
        aIn.read(reinterpret_cast<char*>(&vByte), 1);
        vRet = aOrder == MM ? (vRet << 8) + vByte : vRet + (vByte << (i * 8));
        // if (aIn.fail())
        //     std::cout << aIn.<< std::endl;

        assert(!aIn.fail());
    }
    return vRet;
}

OmeTiffHeader ReadHeader(std::istream& aIn) {
    // TODO handle errors better
    OmeTiffHeader vRet;
    aIn.read(reinterpret_cast<char*>(&vRet.mByteOrder), 2);
    assert(!aIn.fail());
    assert(vRet.mByteOrder == MM || vRet.mByteOrder == II);
    const uint16_t vVersion = static_cast<uint16_t>(ReadInt(aIn, vRet.mByteOrder, 2));
    assert(vVersion == 42 || vVersion == 43);
    vRet.mVersion = vVersion == 42 ? CLASSIC : BIGTIFF;
    switch (vRet.mVersion) {
        case CLASSIC:
            vRet.mOffsetOfFirstIFD = ReadInt(aIn, vRet.mByteOrder, 4);
            vRet.mOffsetSize = 4;
            break;
        case BIGTIFF:
            vRet.mOffsetSize = ReadInt(aIn, vRet.mByteOrder, 2);
            const uint16_t vZero = ReadInt(aIn, vRet.mByteOrder, 2);
            assert(vZero == 0);
            assert(vRet.mOffsetSize == 8);
            vRet.mOffsetOfFirstIFD = ReadInt(aIn, vRet.mByteOrder, 8);
            break;
    }
    return vRet;
}

size_t getDataSize(const FieldType aField) {
    switch (aField) {
        case BYTE:
            return 1;
        case ASCII:
            return 1;
        case SHORT:
            return 2;
        case LONG:
            return 4;
        case RATIONAL:
            return 8;
        case SRATIONAL:
            return 8;
        case SBYTE:
            return 1;
        case UNDEFINED:
            return 1;
        case SSHORT:
            return 2;
        case SLONG:
            return 4;
        case FLOAT:
            return 4;
        case DOUBLE:
            return 8;
        case TIFF_LONG8:
            return 8;
        case TIFF_SLONG8:
            return 8;
        case TIFF_IFD8:
            return 8;
        default:
            assert(false);
    }
    return 0;
}

uint64_t ReadOffset(std::istream& aIn, const OmeTiffHeader& aHeader) {
    return ReadInt(aIn, aHeader.mByteOrder, aHeader.mOffsetSize);
}

DirectoryEntry ReadDirectoryEntry(std::istream& aIn, const OmeTiffHeader& aHeader) {
    DirectoryEntry vRet;
    vRet.mOwnOffset = aIn.tellg();
    reinterpret_cast<uint16_t&>(vRet.mTag) =
      static_cast<uint16_t>(ReadInt(aIn, aHeader.mByteOrder, 2));
    uint16_t vType = static_cast<uint16_t>(ReadInt(aIn, aHeader.mByteOrder, 2));
    if ((vType > 12 || vType == 0) && vType != 16 && vType != 17 && vType != 18) {
        // assert(false);
        switch (aHeader.mVersion) {
            case CLASSIC:
                ReadInt(aIn, aHeader.mByteOrder, 8);
                break;
            case BIGTIFF:
                ReadInt(aIn, aHeader.mByteOrder, 16);
                break;
        }
        vRet.mType = UNKNOWN;
        vRet.mCount = 0;
        vRet.mOffset = 0;
        std::cerr << "Unknown field (" << vType << ") at offset: " << aIn.tellg() << std::endl;
        return vRet;
    }
    reinterpret_cast<uint16_t&>(vRet.mType) = vType;

    vRet.mOffset = 0;
    vRet.mCount = ReadOffset(aIn, aHeader);
    const uint32_t vSize = getDataSize(vRet.mType);
    const uint32_t vLength = vRet.mCount * vSize;
    if (vLength > aHeader.mOffsetSize) {
        vRet.mOffset = ReadOffset(aIn, aHeader);
        vRet.mPointed = true;
    }
    else {
        vRet.mPointed = false;
        for (uint32_t i = 0; i < vRet.mCount; ++i) {
            switch (vRet.mType) {
                case BYTE:
                    vRet.mBytes[i] = static_cast<uint8_t>(ReadInt(aIn, aHeader.mByteOrder, vSize));
                    break;
                case ASCII:
                    vRet.mASCII[i] = static_cast<int8_t>(ReadInt(aIn, aHeader.mByteOrder, vSize));
                    break;
                case SHORT:
                    vRet.mShorts[i] =
                      static_cast<uint16_t>(ReadInt(aIn, aHeader.mByteOrder, vSize));
                    break;
                case LONG:
                    vRet.mLong[i] = ReadInt(aIn, aHeader.mByteOrder, vSize);
                    break;
                case SBYTE:
                    vRet.mSBytes[i] = static_cast<int8_t>(ReadInt(aIn, aHeader.mByteOrder, vSize));
                    break;
                case UNDEFINED:
                    vRet.mUndefined[i] =
                      static_cast<int8_t>(ReadInt(aIn, aHeader.mByteOrder, vSize));
                    break;
                case SSHORT:
                    vRet.mSShorts[i] =
                      static_cast<int16_t>(ReadInt(aIn, aHeader.mByteOrder, vSize));
                    break;
                case SLONG:
                    vRet.mSLong[i] = static_cast<int32_t>(ReadInt(aIn, aHeader.mByteOrder, vSize));
                    break;
                case FLOAT:
                    // TODO is this machine IEEE standard?
                    reinterpret_cast<uint32_t&>(vRet.mFloat[i]) =
                      ReadInt(aIn, aHeader.mByteOrder, vSize);
                    break;
                case RATIONAL:
                    vRet.mRational[i].mNumerator = ReadInt(aIn, aHeader.mByteOrder, 4);
                    vRet.mRational[i].mDenominator = ReadInt(aIn, aHeader.mByteOrder, 4);
                    break;
                case SRATIONAL:
                    vRet.mSRational[i].mNumerator =
                      static_cast<int32_t>(ReadInt(aIn, aHeader.mByteOrder, 4));
                    vRet.mSRational[i].mDenominator =
                      static_cast<int32_t>(ReadInt(aIn, aHeader.mByteOrder, 4));
                    break;
                case DOUBLE:
                    // TODO is this machine IEEE standard?
                    reinterpret_cast<uint32_t&>(vRet.mDouble) =
                      ReadInt(aIn, aHeader.mByteOrder, vSize);
                    break;
                case TIFF_LONG8:
                    vRet.mTiffLong[i] = ReadInt(aIn, aHeader.mByteOrder, vSize);
                    break;
                case TIFF_SLONG8:
                    vRet.mTiffSLong[i] =
                      static_cast<int64_t>(ReadInt(aIn, aHeader.mByteOrder, vSize));
                    break;
                case TIFF_IFD8:
                    vRet.mTiffIFD[i] = ReadInt(aIn, aHeader.mByteOrder, vSize);
                    break;
                case UNKNOWN:
                    vRet.mBytes[i] = static_cast<uint8_t>(ReadInt(aIn, aHeader.mByteOrder, vSize));
                    break;
            }
        }
        if (vLength < aHeader.mOffsetSize)
            ReadInt(aIn, aHeader.mByteOrder, aHeader.mOffsetSize - vLength);
    }
    return vRet;
}  // namespace OmeTiffFormat

IFD IFD::ReadIFD(std::istream& aIn, const OmeTiffHeader& aHeader, uint64_t aOffset) {
    aIn.seekg(aOffset);
    IFD vRet;
    vRet.mHeader = aHeader;

    switch (aHeader.mVersion) {
        case CLASSIC:
            vRet.mNum = static_cast<uint16_t>(ReadInt(aIn, aHeader.mByteOrder, 2));
            break;
        case BIGTIFF:
            vRet.mNum = ReadInt(aIn, aHeader.mByteOrder, 8);
            break;
    }
    vRet.mEntries.resize(vRet.mNum);
    for (uint32_t i = 0; i < vRet.mNum; ++i) {
        vRet.mEntries[i] = ReadDirectoryEntry(aIn, aHeader);
    }
    vRet.mOffset = ReadOffset(aIn, aHeader);
    assert(!aIn.fail());

    return vRet;
}

PhotonmetricInterpretation IFD::GetPhotonmetricInterpretation(std::istream& aIn) const {
    const DirectoryEntry& vEntry = FindAndAssert(PHOTONMETRICINTERPRETATION);
    assert(vEntry.mType == SHORT);
    assert(vEntry.mCount == 1);
    PhotonmetricInterpretation vRet;
    reinterpret_cast<uint16_t&>(vRet) = static_cast<uint16_t>(vEntry.ToUnsigned(mHeader, aIn, 0));
    return vRet;
}

Compression IFD::GetCompression(std::istream& aIn) const {
    const DirectoryEntry& vEntry = FindAndAssert(COMPRESSION);
    assert(vEntry.mType == SHORT);
    assert(vEntry.mCount == 1);
    Compression vRet;
    reinterpret_cast<uint16_t&>(vRet) = static_cast<uint16_t>(vEntry.ToUnsigned(mHeader, aIn, 0));
    return vRet;
}

uint64_t IFD::GetImageLength(std::istream& aIn) const {
    return GetUnsigned(IMAGELENGTH, aIn, 1);
}

uint64_t IFD::GetImageWidth(std::istream& aIn) const {
    return GetUnsigned(IMAGEWIDTH, aIn, 1);
}

ResolutionUnit IFD::GetResolutionUnit(std::istream& aIn) const {
    const size_t vInd = Find(RESOLUTIONUNIT);
    if (vInd == sNotFound)
        return INCH;  //Default value
    const DirectoryEntry& vEntry = mEntries[vInd];
    assert(vEntry.mType == SHORT);
    assert(vEntry.mCount == 1);
    ResolutionUnit vRet;
    reinterpret_cast<uint16_t&>(vRet) = static_cast<uint16_t>(vEntry.ToUnsigned(mHeader, aIn, 0));
    return vRet;
}

Rational IFD::GetXResolution(std::istream& aIn) const {
    const DirectoryEntry& vEntry = FindAndAssert(XRESOLUTION);
    assert(vEntry.IsRational());
    assert(vEntry.mCount == 1);
    return vEntry.ToRational(mHeader, aIn, 0);
}

Rational IFD::GetYResolution(std::istream& aIn) const {
    const DirectoryEntry& vEntry = FindAndAssert(YRESOLUTION);
    assert(vEntry.IsRational());
    assert(vEntry.mCount == 1);
    return vEntry.ToRational(mHeader, aIn, 0);
}

uint64_t IFD::GetRowsPerStrip(std::istream& aIn) const {
    if (!HasField(ROWSPERSTRIP))
        return std::numeric_limits<uint32_t>::max();
    return GetUnsigned(ROWSPERSTRIP, aIn, 1);
}

uint64_t IFD::GetStripsPerImage(std::istream& aIn) const {
    const auto vImageLength = GetImageLength(aIn);
    const auto vRowsPerStrip = GetRowsPerStrip(aIn);
    return (vImageLength + vRowsPerStrip - 1) / vRowsPerStrip;
}

OmeUint64Vec IFD::GetStripOffsets(std::istream& aIn) const {
    return GetOmeVector<OmeUint64Vec>(STRIPOFFSETS, aIn);
}

OmeUint64Vec IFD::GetStripByteCounts(std::istream& aIn) const {
    return GetOmeVector<OmeUint64Vec>(STRIPBYTECOUNTS, aIn);
}

std::string IFD::GetString(const OmeTiffTag aTag, std::istream& aIn,
                           const std::string& aDeafult) const {
    const size_t vInd = Find(aTag);
    if (vInd == sNotFound || mEntries[vInd].mCount == 0)
        return aDeafult;
    const DirectoryEntry& vEntry = mEntries[vInd];
    assert(vEntry.IsString());
    return vEntry.ToString(mHeader, aIn, 0);
}

std::string IFD::GetSoftware(std::istream& aIn) const {
    return GetString(SOFTWARE, aIn, "");
}

std::string IFD::GetDateTime(std::istream& aIn) const {
    return GetString(DATETIME, aIn, "");
}

std::string IFD::GetArtist(std::istream& aIn) const {
    return GetString(ARTIST, aIn, "");
}

std::string IFD::GetCopyright(std::istream& aIn) const {
    return GetString(COPYRIGHT, aIn, "");
}

std::string IFD::GetComputer(std::istream& aIn) const {
    return GetString(HOSTCOMPUTER, aIn, "");
}

std::string IFD::GetImageDescription(std::istream& aIn) const {
    return GetString(IMAGEDESCRIPTION, aIn, "");
}

std::string IFD::GetMake(std::istream& aIn) const {
    return GetString(MAKE, aIn, "");
}

std::string IFD::GetModel(std::istream& aIn) const {
    return GetString(MODEL, aIn, "");
}

std::vector<uint64_t> IFD::GetBitsPerSample(std::istream& aIn) const {
    const auto vRet = GetUnsigneds(BITSPERSAMPLE, aIn);
    assert(vRet.size() == GetSamplesPerPixel(aIn));
    return vRet;
}

uint64_t IFD::GetNewSubfileType(std::istream& aIn) const {
    if (!HasField(NEWSUBFFILETYPE))
        return 0;
    return GetUnsigned(NEWSUBFFILETYPE, aIn, 1);
}

SubfileType IFD::GetSubfileType(std::istream& aIn) const {
    return ReadIntoEnum<SubfileType, uint16_t>(SUBFILETYPE, aIn);
}

Thresholding IFD::GetThresholding(std::istream& aIn) const {
    if (!HasField(THRESHOLDING))
        return NO_DITHERING_OR_HALFTONING;
    return ReadIntoEnum<Thresholding, uint16_t>(THRESHOLDING, aIn);
}

uint16_t IFD::GetSamplesPerPixel(std::istream& aIn) const {
    if (!HasField(SAMPLESPERPIXEL))
        return 1;
    return GetUnsigned(SAMPLESPERPIXEL, aIn, 1);
}

uint16_t IFD::GetCellLength(std::istream& aIn) const {
    return GetUnsigned(CELLLENGTH, aIn, 1);
}

uint16_t IFD::GetCellWidth(std::istream& aIn) const {
    return GetUnsigned(CELLLENGTH, aIn, 1);
}

FillOrder IFD::GetFillOrder(std::istream& aIn) const {
    if (!HasField(FILLORDER))
        return HIGHTTOLOW;
    return ReadIntoEnum<FillOrder, uint16_t>(FILLORDER, aIn);
}

uint64_t IFD::GetFreeByteCountsSize(std::istream& aIn) const {
    if (!HasField(FREEBYTECOUNTS))
        return 0;
    else
        return mEntries[Find(FREEBYTECOUNTS)].mCount;
}

std::vector<uint64_t> IFD::GetMaxSampleValue(std::istream& aIn) const {
    if (HasField(MAXSAMPLEVALUE)) {
        std::vector<uint64_t> vRet(GetSamplesPerPixel(aIn));
        const auto vBitsPerSample = GetBitsPerSample(aIn);
        for (uint32_t i = 0; i < vRet.size(); ++i) {
            vRet[i] = (1u << vBitsPerSample[i]) - 1;
        }
        return vRet;
    }
    else {
        auto vRet = GetUnsigneds(MAXSAMPLEVALUE, aIn);
        assert(vRet.size() == GetSamplesPerPixel(aIn));
        return vRet;
    }
}

std::vector<uint64_t> IFD::GetMinSampleValue(std::istream& aIn) const {
    if (HasField(MINSAMPLEVALUE)) {
        return std::vector<uint64_t>(GetSamplesPerPixel(aIn), 0);
    }
    else {
        auto vRet = GetUnsigneds(MINSAMPLEVALUE, aIn);
        assert(vRet.size() == GetSamplesPerPixel(aIn));
        return vRet;
    }
}

std::vector<uint64_t> IFD::GetFreeByteCounts(std::istream& aIn) const {
    // TODO implement cacher
    std::vector<uint64_t> vRet;
    if (!HasField(FREEBYTECOUNTS))
        return vRet;
    const DirectoryEntry& vEntry = mEntries[Find(FREEBYTECOUNTS)];
    for (uint32_t i = 0; i < vEntry.mCount; ++i) {
        vRet[i] = vEntry.ToUnsigned(mHeader, aIn, i);
    }
    return vRet;
}

std::vector<uint64_t> IFD::GetUnsigneds(const OmeTiffTag aTag, std::istream& aIn) const {
    std::vector<uint64_t> vRet;
    if (!HasField(aTag))
        return vRet;
    const DirectoryEntry& vEntry = mEntries[Find(aTag)];
    vRet.resize(vEntry.mCount);
    for (uint32_t i = 0; i < vEntry.mCount; ++i) {
        vRet[i] = vEntry.ToUnsigned(mHeader, aIn, i);
    }
    return vRet;
}

std::vector<int64_t> IFD::GetSigneds(const OmeTiffTag aTag, std::istream& aIn) const {
    std::vector<int64_t> vRet;
    if (!HasField(aTag))
        return vRet;
    const DirectoryEntry& vEntry = mEntries[Find(aTag)];
    vRet.resize(vEntry.mCount);
    for (uint32_t i = 0; i < vEntry.mCount; ++i) {
        vRet[i] = vEntry.ToSigned(mHeader, aIn, i);
    }
    return vRet;
}

uint64_t IFD::GetFreeOffsetsSize(std::istream& aIn) const {
    if (!HasField(FREEOFFSETS))
        return 0;
    else
        return mEntries[Find(FREEOFFSETS)].mCount;
}

std::vector<uint64_t> IFD::GetFreeOffsets(std::istream& aIn) const {
    std::vector<uint64_t> vRet;
    if (!HasField(FREEOFFSETS))
        return vRet;
    const DirectoryEntry& vEntry = mEntries[Find(FREEOFFSETS)];
    for (uint32_t i = 0; i < vEntry.mCount; ++i) {
        vRet[i] = vEntry.ToUnsigned(mHeader, aIn, i);
    }
    return vRet;
}

std::vector<ExtraSamples> IFD::GetExtraSampleData(std::istream& aIn) const {
    std::vector<ExtraSamples> vRet;
    const size_t vInd = Find(EXTRASAMPLES);
    if (vInd == sNotFound)
        return vRet;
    const DirectoryEntry& vEntry = mEntries[vInd];
    assert(vEntry.mType == SHORT);
    for (uint32_t i = 0; i < vEntry.mCount; ++i) {
        reinterpret_cast<uint16_t&>(vRet[i]) =
          static_cast<uint16_t>(vEntry.ToUnsigned(mHeader, aIn, i));
    }
    return vRet;
}

GrayResponseUnit IFD::GetGrayResponseUnit(std::istream& aIn) const {
    if (!HasField(GRAYRESPONSEUNIT))
        return HUNDREDTH;
    const DirectoryEntry& vEntry = FindAndAssert(GRAYRESPONSEUNIT);
    assert(vEntry.IsUnsigned());
    uint16_t vValue = vEntry.ToUnsigned(mHeader, aIn, 1);
    GrayResponseUnit vRet;
    assert(vValue >= 1 && vValue <= 5);
    reinterpret_cast<uint16_t&>(vRet) = vValue;
    return vRet;
}

Orientation IFD::GetOrientation(std::istream& aIn) const {
    if (!HasField(ORIENTATION))
        return TOP_LEFT;
    return ReadIntoEnum<Orientation, uint16_t>(ORIENTATION, aIn);
}

PlanarConfiguration IFD::GetPlanarConfiguration(std::istream& aIn) const {
    if (!HasField(PLANARCONFIGURATION))
        return CHUNKY;
    return ReadIntoEnum<PlanarConfiguration, uint16_t>(PLANARCONFIGURATION, aIn);
}

uint64_t IFD::GetUnsigned(const OmeTiffTag aTag, std::istream& aIn, size_t aRequiredCount) const {
    const DirectoryEntry& vEntry = FindAndAssert(aTag);
    assert(vEntry.IsUnsigned());
    if (aRequiredCount > 0)
        assert(vEntry.mCount == aRequiredCount);
    return vEntry.ToUnsigned(mHeader, aIn, 0);
}

int64_t IFD::GetSigned(const OmeTiffTag aTag, std::istream& aIn, size_t aRequiredCount) const {
    const DirectoryEntry& vEntry = FindAndAssert(aTag);
    assert(vEntry.IsUnsigned());
    if (aRequiredCount > 0)
        assert(vEntry.mCount == aRequiredCount);
    return vEntry.ToSigned(mHeader, aIn, 0);
}

bool IFD::HasField(const OmeTiffTag aField) const noexcept {
    return Find(aField) != sNotFound;
}

size_t IFD::Find(uint16_t aTag) const noexcept {
    // Entries are stored in ascending order by Tag
    size_t a = 0;
    size_t b = mEntries.size();
    while (a + 1 < b) {
        size_t m = (a + b) / 2;
        if (aTag < mEntries[m].mTag)
            b = m;
        else
            a = m;
    }
    if (mEntries[a].mTag == aTag)
        return a;
    return sNotFound;
}

const DirectoryEntry& IFD::FindAndAssert(uint16_t aTag) const {
    size_t vInd = Find(aTag);
    assert(vInd != sNotFound);
    return mEntries[vInd];
}

bool DirectoryEntry::IsUnsigned() const noexcept {
    return mType == BYTE || mType == SHORT || mType == LONG || mType == TIFF_LONG8;
}

uint64_t DirectoryEntry::ToUnsigned(const OmeTiffHeader& aHeader, std::istream& aIn,
                                    size_t aIndex) const {
    MoveToOffset(aIn, aIndex);
    switch (mType) {
        case BYTE:
            if (mPointed)
                return static_cast<int8_t>(ReadInt(aIn, aHeader.mByteOrder, 1));
            return mBytes[aIndex];
        case SHORT:
            if (mPointed)
                return static_cast<int16_t>(ReadInt(aIn, aHeader.mByteOrder, 2));
            return mShorts[aIndex];
        case LONG:
            if (mPointed)
                return static_cast<int32_t>(ReadInt(aIn, aHeader.mByteOrder, 4));
            return mLong[aIndex];
        case TIFF_LONG8:
            if (mPointed)
                return ReadInt(aIn, aHeader.mByteOrder, 8);
            return mTiffLong[aIndex];
        default:
            assert(false);
    }
    return 0;
}

bool DirectoryEntry::IsSigned() const noexcept {
    return mType == SBYTE || mType == SSHORT || mType == SLONG || mType == TIFF_SLONG8;
}

uint64_t DirectoryEntry::ToSigned(const OmeTiffHeader& aHeader, std::istream& aIn,
                                  size_t aIndex) const {
    MoveToOffset(aIn, aIndex);
    switch (mType) {
        case SBYTE:
            if (mPointed)
                return static_cast<int8_t>(ReadInt(aIn, aHeader.mByteOrder, 1));
            return mSBytes[aIndex];
        case SSHORT:
            if (mPointed)
                return static_cast<int16_t>(ReadInt(aIn, aHeader.mByteOrder, 2));
            return mSShorts[aIndex];
        case SLONG:
            if (mPointed)
                return static_cast<int32_t>(ReadInt(aIn, aHeader.mByteOrder, 3));
            return mSLong[aIndex];
        case TIFF_SLONG8:
            if (mPointed)
                return static_cast<int64_t>(ReadInt(aIn, aHeader.mByteOrder, 4));
            return mTiffSLong[aIndex];
        default:
            assert(false);
    }
    return 0;
}

bool DirectoryEntry::IsRational() const noexcept {
    return mType == RATIONAL;
}

Rational DirectoryEntry::ToRational(const OmeTiffHeader& aHeader, std::istream& aIn,
                                    size_t aIndex) const {
    MoveToOffset(aIn, aIndex);
    if (mPointed)
        return Rational{static_cast<uint32_t>(ReadInt(aIn, aHeader.mByteOrder, 4)),
                        static_cast<uint32_t>(ReadInt(aIn, aHeader.mByteOrder, 4))};
    else
        return mRational[0];
}

bool DirectoryEntry::isSignedRational() const noexcept {
    return mType == SRATIONAL;
}

SRational DirectoryEntry::ToSignedRational(const OmeTiffHeader& aHeader, std::istream& aIn,
                                           size_t aIndex) const {
    MoveToOffset(aIn, aIndex);
    if (mPointed)
        return SRational{static_cast<int32_t>(ReadInt(aIn, aHeader.mByteOrder, 4)),
                         static_cast<int32_t>(ReadInt(aIn, aHeader.mByteOrder, 4))};
    else
        return mSRational[0];
}

void DirectoryEntry::MoveToOffset(std::istream& aIn, const size_t aIndex) const {
    if (mPointed)
        aIn.seekg(mOffset + getDataSize(mType) * aIndex);
}

bool DirectoryEntry::IsChar() const noexcept {
    return mType == ASCII;
}

char DirectoryEntry::ToChar(const OmeTiffHeader& aHeader, std::istream& aIn, size_t aIndex) const {
    MoveToOffset(aIn, aIndex);
    if (mPointed)
        return static_cast<char>(ReadInt(aIn, aHeader.mByteOrder, 1));
    else
        return mASCII[aIndex];
}

bool DirectoryEntry::IsString() const noexcept {
    return IsChar();
}

std::string DirectoryEntry::ToString(const OmeTiffHeader& aHeader, std::istream& aIn,
                                     size_t aIndex) const {
    MoveToOffset(aIn, aIndex);
    size_t vInd = 0;
    const auto c = [&] {
        if (mPointed)
            return static_cast<char>(ReadInt(aIn, aHeader.mByteOrder, 1));
        else
            return static_cast<char>(mASCII[vInd++]);
    };
    // TODO this is slow, it can be optimized
    // The strings are sperated by a null, It always has to look for the aIndex-th null
    // TODO what if there is no aIndex-th string?
    for (uint32_t i = 0; i < aIndex; ++i) {
        while (c() != 0) {
        }
    }
    std::string vRet = "";
    char cc;
    while ((cc = c()) != 0)
        vRet += cc;
    return vRet;
}

UniquePtr<OmeCompression> IFD::GetComponentStreamChunky(std::istream& aIn) const {
    const auto vStrips = GetStripsPerImage(aIn);
    auto nextStrip = [&, vStrips, mOffsets = GetStripOffsets(aIn), mSizes = GetStripByteCounts(aIn),
                      i = 0]() mutable -> UniquePtr<OmeStream<uint8_t>> {
        if (i >= vStrips)
            return nullptr;
        return GetComponentStreamChunky(aIn, i++, mOffsets, mSizes);
    };
    UniquePtr<OmeStream<uint8_t>> vStream =
      makeUnique<OmeBitStreamConnecter<decltype(nextStrip)>>(std::move(nextStrip));
    return GetCompression(aIn, std::move(vStream));
}

UniquePtr<OmeStream<uint8_t>> IFD::GetComponentStreamChunky(std::istream& aIn, uint64_t aStripIndex,
                                                            OmeUint64Vec& aOffsets,
                                                            OmeUint64Vec& aCounts) const {
    //TODO this vector could be stored in the lambda and reused
    return makeUnique<OmeBitStream>(
      OmeByteVector(aIn, aOffsets[aStripIndex], sCacheSize, aCounts[aStripIndex]));
}

UniquePtr<OmeCompression> IFD::GetComponentStreamPlanar(std::istream& aIn,
                                                        uint64_t aComponentIndex) const {
    const auto vStrips = GetStripsPerImage(aIn);
    auto nextStrip = [&, vStrips, aComponentIndex, mOffsets = GetStripOffsets(aIn), i = 0,
                      mSizes = GetStripByteCounts(aIn)]() mutable -> UniquePtr<OmeStream<uint8_t>> {
        if (i >= vStrips)
            return nullptr;
        return GetComponentStreamPlanar(aIn, aComponentIndex, i++, mOffsets, mSizes);
    };
    UniquePtr<OmeStream<uint8_t>> vStream =
      makeUnique<OmeBitStreamConnecter<decltype(nextStrip)>>(std::move(nextStrip));
    return GetCompression(aIn, std::move(vStream));
}

UniquePtr<OmeStream<uint8_t>> IFD::GetComponentStreamPlanar(std::istream& aIn,
                                                            uint64_t aComponentIndex,
                                                            uint64_t aStripIndex,
                                                            OmeUint64Vec& aOffsets,
                                                            OmeUint64Vec& aCounts) const {
    return makeUnique<OmeBitStream>(
      OmeByteVector(aIn, aOffsets[aStripIndex + aComponentIndex * aOffsets.size()], sCacheSize,
                    aCounts[aStripIndex + aComponentIndex * aOffsets.size()]));
}

UniquePtr<OmeCompression> IFD::GetCompression(std::istream& aIn,
                                              UniquePtr<OmeStream<uint8_t>>&& aStream) const {
    Compression vCompression = GetCompression(aIn);
    switch (vCompression) {
        case NONE:
            return makeUnique<OmeCompressionNone>(std::move(aStream));
        case CCITT:
            assert(false);
        case PACKBITS:
            assert(false);
    }
    // This code should never be reached
    return nullptr;
}

}  // namespace OmeTiffFormat
