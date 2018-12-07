#pragma once

#include <cassert>
#include <cstdint>
#include <iostream>
#include <vector>

#include "Core/Public/FileIO/Compressions/OmeCompression.h"
#include "Core/Public/FileIO/OmeBitStream.h"
#include "Core/Public/FileIO/OmeBitStreamConnecter.h"
#include "Core/Public/FileIO/OmeByteVector.h"
#include "Core/Public/FileIO/OmeComponentStream.h"
#include "Core/Public/FileIO/OmeStream.h"

namespace OmeTiffFormat
{
enum OmeTiffByteOrder : uint16_t
{
    MM = 0x4d4d,  // "MM"
    II = 0x4949   // "II"
};

enum OmeTiffVersion : uint16_t
{
    CLASSIC = 42,
    BIGTIFF = 43
};

enum FieldType : uint16_t
{
    UNKNOWN = 0,
    BYTE = 1,
    ASCII = 2,
    SHORT = 3,
    LONG = 4,
    RATIONAL = 5,
    SBYTE = 6,
    UNDEFINED = 7,
    SSHORT = 8,
    SLONG = 9,
    SRATIONAL = 10,
    FLOAT = 11,
    DOUBLE = 12,
    TIFF_LONG8 = 16,
    TIFF_SLONG8 = 17,
    TIFF_IFD8 = 18,
};

struct OmeTiffHeader
{
    OmeTiffByteOrder mByteOrder;
    OmeTiffVersion mVersion;
    uint64_t mOffsetOfFirstIFD;
    uint32_t mOffsetSize = 4;
};

struct Rational
{
    uint32_t mNumerator;
    uint32_t mDenominator;
};

struct SRational
{
    int32_t mNumerator;
    int32_t mDenominator;
};

enum OmeTiffTag : uint16_t
{
    PHOTONMETRICINTERPRETATION = 262,
    COMPRESSION = 259,
    IMAGELENGTH = 257,
    IMAGEWIDTH = 256,
    RESOLUTIONUNIT = 296,
    XRESOLUTION = 282,
    YRESOLUTION = 283,
    ROWSPERSTRIP = 278,
    STRIPOFFSETS = 273,
    STRIPBYTECOUNTS = 279,
    SOFTWARE = 305,
    DATETIME = 306,
    BITSPERSAMPLE = 258,
    COLORMAP = 320,
    SAMPLESPERPIXEL = 277,

    ARTIST = 315,
    CELLLENGTH = 265,
    CELLWIDTH = 264,
    COPYRIGHT = 33432,
    EXTRASAMPLES = 338,
    FILLORDER = 266,
    FREEBYTECOUNTS = 289,
    FREEOFFSETS = 288,
    GRAYRESPONSECURVE = 291,
    GRAYRESPONSEUNIT = 290,
    HOSTCOMPUTER = 316,
    IMAGEDESCRIPTION = 270,
    MAKE = 271,
    MAXSAMPLEVALUE = 281,
    MINSAMPLEVALUE = 280,
    MODEL = 272,
    NEWSUBFFILETYPE = 254,
    ORIENTATION = 274,
    PLANARCONFIGURATION = 284,
    SUBFILETYPE = 255,
    THRESHOLDING = 263
};

struct DirectoryEntry
{
    OmeTiffTag mTag;
    FieldType mType;
    uint64_t mCount;
    union
    {
        uint64_t mOffset;
        uint8_t mBytes[8];
        int8_t mASCII[8];
        uint16_t mShorts[4];
        uint32_t mLong[2];
        int8_t mSBytes[8];
        uint8_t mUndefined[8];
        uint16_t mSShorts[4];
        uint32_t mSLong[2];
        float mFloat[2];
        double mDouble[1];
        Rational mRational[1];
        SRational mSRational[1];
        uint64_t mTiffLong[1];
        int64_t mTiffSLong[1];
        uint64_t mTiffIFD[1];
    };
    uint64_t mOwnOffset;
    bool mPointed;
    bool IsUnsigned() const noexcept;
    uint64_t ToUnsigned(const OmeTiffHeader& aHeader, std::istream& aIn, size_t aIndex) const;
    bool IsSigned() const noexcept;
    uint64_t ToSigned(const OmeTiffHeader& aHeader, std::istream& aIn, size_t aIndex) const;
    bool IsRational() const noexcept;
    Rational ToRational(const OmeTiffHeader& aHeader, std::istream& aIn, size_t aIndex) const;
    bool isSignedRational() const noexcept;
    SRational ToSignedRational(const OmeTiffHeader& aHeader, std::istream& aIn,
                               size_t aIndex) const;
    bool IsChar() const noexcept;
    char ToChar(const OmeTiffHeader& aHeader, std::istream& aIn, size_t aIndex) const;
    bool IsString() const noexcept;
    std::string ToString(const OmeTiffHeader& aHeader, std::istream& aIn, size_t aIndex) const;
    void MoveToOffset(std::istream& aIn, const size_t aIndex) const;
};

enum PhotonmetricInterpretation : uint16_t
{
    // Bilevel and grayscale images
    WHITEISZERO = 0,
    BLACKISZERO = 1,
    // Palette-color
    PALETTECOLOR = 3,
    // Full rgb
    RGB = 2,
    TRANSPARENCYMASK = 4
};

enum Compression : uint16_t
{
    NONE = 1,
    CCITT = 2,
    PACKBITS = 32773
};

enum ResolutionUnit : uint16_t
{
    NOUNIT = 1,
    INCH = 2,
    CENTIMETER = 32773
};

enum ExtraSamples : uint16_t
{
    UNSPECIFIED = 0,
    ASSOCIATEDALPHA = 1,
    UNASSOCIATEDALPHA = 2,
};

enum GrayResponseUnit : uint16_t
{
    TENTH = 1,
    HUNDREDTH = 2,
    THOUSANDTH = 3,
    TEN_THOUSANDTH = 4,
    HUNDREDTH_THOUSANDTH = 5
};

// bit = 1 -> true
enum NewSubfileTypeBit : uint64_t
{
    REDUCED_RESOLUTION_BIT = 1 << 0,
    SINGLE_PAGE_BIT = 1 << 1,
    TRANSPARENCY_BIT = 1 << 2
};

enum SubfileType : uint16_t
{
    FULL_RESOLUTION = 1,
    REDUCED_RESOLUTION = 2,
    SINGLE_PAGE = 3,
};

enum Orientation : uint16_t
{
    // [0th row represents]_[0th coloumn represents]
    TOP_LEFT = 1,
    TOP_RIGHT = 2,
    BOTTOM_RIGHT = 3,
    BOTTOM_LEFT = 4,
    LEFT_TOP = 5,
    RIGHT_TOP = 6,
    RIGHT_BOTTOM = 7,
    LEFT_BOTTOM = 8,
};

enum PlanarConfiguration : uint16_t
{
    CHUNKY = 1,
    PLANAR = 2
};

enum Thresholding : uint16_t
{
    NO_DITHERING_OR_HALFTONING = 1,
    DITHERING_OR_HALFTONING = 2,
    RANDOMIZED = 3
};

enum FillOrder : uint16_t
{
    HIGHTTOLOW = 1,
    LOWTOHIGHT = 2
};

size_t getDataSize(const FieldType aField);

class IFD
{
  public:
    static constexpr size_t sCacheSize = 64 << 10;  //64kb
    uint64_t getNum() const noexcept { return mNum; }
    uint64_t getNext() const noexcept { return mOffset; }

    static IFD ReadIFD(std::istream& aIn, const OmeTiffHeader& aHeader, uint64_t aOffset);

    PhotonmetricInterpretation GetPhotonmetricInterpretation(std::istream& aIn) const;
    Compression GetCompression(std::istream& aIn) const;
    uint64_t GetImageLength(std::istream& aIn) const;
    uint64_t GetImageWidth(std::istream& aIn) const;
    ResolutionUnit GetResolutionUnit(std::istream& aIn) const;
    Rational GetXResolution(std::istream& aIn) const;
    Rational GetYResolution(std::istream& aIn) const;
    uint64_t GetRowsPerStrip(std::istream& aIn) const;
    // std::vector<uint64_t> GetStripOffsets(std::istream& aIn) const;
    // std::vector<uint64_t> GetStripByteCounts(std::istream& aIn) const;
    std::string GetSoftware(std::istream& aIn) const;
    std::string GetDateTime(std::istream& aIn) const;
    std::vector<uint64_t> GetBitsPerSample(std::istream& aIn) const;
    uint16_t GetSamplesPerPixel(std::istream& aIn) const;
    std::string GetArtist(std::istream& aIn) const;
    uint16_t GetCellLength(std::istream& aIn) const;
    uint16_t GetCellWidth(std::istream& aIn) const;
    std::string GetCopyright(std::istream& aIn) const;
    std::vector<ExtraSamples> GetExtraSampleData(std::istream& aIn) const;
    FillOrder GetFillOrder(std::istream& aIn) const;
    uint64_t GetFreeByteCountsSize(std::istream& aIn) const;
    std::vector<uint64_t> GetFreeByteCounts(std::istream& aIn) const;
    uint64_t GetFreeOffsetsSize(std::istream& aIn) const;
    std::vector<uint64_t> GetFreeOffsets(std::istream& aIn) const;
    GrayResponseUnit GetGrayResponseUnit(std::istream& aIn) const;
    std::string GetComputer(std::istream& aIn) const;
    std::string GetImageDescription(std::istream& aIn) const;
    std::string GetMake(std::istream& aIn) const;
    std::vector<uint64_t> GetMaxSampleValue(std::istream& aIn) const;
    std::vector<uint64_t> GetMinSampleValue(std::istream& aIn) const;
    std::string GetModel(std::istream& aIn) const;
    uint64_t GetNewSubfileType(std::istream& aIn) const;
    Orientation GetOrientation(std::istream& aIn) const;
    PlanarConfiguration GetPlanarConfiguration(std::istream& aIn) const;
    uint64_t GetStripsPerImage(std::istream& aIn) const;
    SubfileType GetSubfileType(std::istream& aIn) const;
    Thresholding GetThresholding(std::istream& aIn) const;

    OmeUint64Vec GetStripOffsets(std::istream& aIn) const;
    OmeUint64Vec GetStripByteCounts(std::istream& aIn) const;

    // Type is not restricted here to integers
    // This allows later implementation for types like floats using tempalte specialization
    template <typename Type>
    OmeComponentStream<Type> GetComponentStream(std::istream& aIn) const {
        PlanarConfiguration vPlanarConfig = GetPlanarConfiguration(aIn);
        FillOrder vFillOrder = GetFillOrder(aIn);
        auto vCompontentSizes = GetBitsPerSample(aIn);
        switch (vPlanarConfig) {
            case CHUNKY:
                return OmeComponentStream<Type>(vCompontentSizes, GetComponentStreamChunky(aIn),
                                                GetImageWidth(aIn), mHeader.mByteOrder == MM,
                                                vFillOrder == HIGHTTOLOW);
            case PLANAR:
                std::vector<UniquePtr<OmeCompression>> vStream(vCompontentSizes.size());
                for (uint32_t i = 0; i < vCompontentSizes.size(); ++i) {
                    vStream[i] = GetComponentStreamPlanar(aIn, i);
                }
                return OmeComponentStream<Type>(vCompontentSizes, std::move(vStream),
                                                GetImageWidth(aIn), mHeader.mByteOrder == MM,
                                                vFillOrder == HIGHTTOLOW);
        }
    }

    bool HasField(const OmeTiffTag aField) const noexcept;

  private:
    static constexpr size_t sNotFound = static_cast<size_t>(-1);
    OmeTiffHeader mHeader;
    uint64_t mNum;
    std::vector<DirectoryEntry> mEntries;
    uint64_t mOffset;

    size_t Find(uint16_t aTag) const noexcept;
    const DirectoryEntry& FindAndAssert(uint16_t aTag) const;

    std::string GetString(const OmeTiffTag aTag, std::istream& aIn,
                          const std::string& aDeafult) const;

    //aRequiredCount = 0 means no requirement
    uint64_t GetUnsigned(const OmeTiffTag aTag, std::istream& aIn, size_t aRequiredCount = 0) const;
    int64_t GetSigned(const OmeTiffTag aTag, std::istream& aIn, size_t aRequiredCount = 0) const;
    std::vector<uint64_t> GetUnsigneds(const OmeTiffTag aTag, std::istream& aIn) const;
    std::vector<int64_t> GetSigneds(const OmeTiffTag aTag, std::istream& aIn) const;

    template <typename Enum, typename BaseType>
    Enum ReadIntoEnum(const OmeTiffTag aTag, std::istream& aIn) const {
        const DirectoryEntry& vEntry = FindAndAssert(aTag);
        assert(vEntry.IsUnsigned());
        const BaseType vValue = vEntry.ToUnsigned(mHeader, aIn, 0);
        Enum vRet;
        // assert(vValue >= 1 && vValue <= 5);
        reinterpret_cast<BaseType&>(vRet) = vValue;
        return vRet;
    }

    template <typename VecType>
    VecType GetOmeVector(const OmeTiffTag aTag, std::istream& aIn) const {
        const DirectoryEntry& vEntry = FindAndAssert(aTag);
        if (vEntry.mPointed)
            return VecType(aIn, vEntry.mOffset, sCacheSize, getDataSize(vEntry.mType),
                           vEntry.mCount, mHeader.mOffsetOfFirstIFD == MM);
        else
            return VecType(aIn, vEntry.mOwnOffset, sCacheSize, getDataSize(vEntry.mType),
                           vEntry.mCount, mHeader.mOffsetOfFirstIFD == MM);
    }

    UniquePtr<OmeCompression> GetComponentStreamChunky(std::istream& aIn) const;
    UniquePtr<OmeStream<uint8_t>> GetComponentStreamChunky(std::istream& aIn, uint64_t aStripIndex,
                                                           OmeUint64Vec& aOffsets,
                                                           OmeUint64Vec& aCounts) const;

    UniquePtr<OmeCompression> GetComponentStreamPlanar(std::istream& aIn,
                                                       uint64_t aComponentIndex) const;
    UniquePtr<OmeStream<uint8_t>> GetComponentStreamPlanar(std::istream& aIn,
                                                           uint64_t aComponentIndex,
                                                           uint64_t aStripIndex,
                                                           OmeUint64Vec& aOffsets,
                                                           OmeUint64Vec& aCounts) const;

    UniquePtr<OmeCompression> GetCompression(std::istream& aIn,
                                             UniquePtr<OmeStream<uint8_t>>&& aStream) const;
};

// Not neccessary
// static_assert(sizeof(DirectoryEntry) == 12);

uint64_t ReadInt(std::istream& aIn, const OmeTiffByteOrder aOrder, uint8_t aLength);
uint64_t ReadOffset(std::istream& aIn, const OmeTiffHeader& aHeader);

OmeTiffHeader ReadHeader(std::istream& aIn);
DirectoryEntry ReadDirectoryEntry(std::istream& aIn, const OmeTiffHeader& aHeader);
}  // namespace OmeTiffFormat
