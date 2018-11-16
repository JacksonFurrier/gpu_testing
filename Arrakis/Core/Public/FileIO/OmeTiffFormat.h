#pragma once

#include <cstdint>
#include <iostream>
#include <vector>

namespace OmeTiffFormat
{
enum OmeTiffByteOrder : uint16_t
{
    MM = 0x4d4d,  // "MM"
    II = 0x4949   // "II"
};

enum FieldType : uint16_t
{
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
    DOUBLE = 12
};

struct OmeTiffHeader
{
    OmeTiffByteOrder mByteOrder;
    uint32_t mOffsetOfFirstIFD;
};

struct DirectoryEntry
{
    uint16_t mTag;
    FieldType mType;
    uint32_t mCount;
    union
    {
        uint32_t mOffset;
        uint8_t mBytes[4];
        int8_t mASCII[4];
        uint16_t mShorts[4];
        uint32_t mLong;
        int8_t mSBytes[4];
        uint8_t mUndefined[4];
        uint16_t mSShorts[4];
        uint32_t mSLong;
        float mFloat;
    };
};

struct IFD
{
    uint16_t mNum;
    std::vector<DirectoryEntry> mEntries;
    uint32_t mOffset;
};

// Not neccessary
// static_assert(sizeof(DirectoryEntry) == 12);

uint32_t ReadInt(std::istream& aIn, const OmeTiffByteOrder aOrder, uint8_t aLength);

OmeTiffHeader ReadHeader(std::istream& aIn);
IFD ReadIFD(std::istream& aIn, const OmeTiffByteOrder aOrder, uint32_t aOffset);
DirectoryEntry ReadDirectoryEntry(std::istream& aIn, const OmeTiffByteOrder aOrder);
size_t getDataSize(const FieldType aField);
}  // namespace OmeTiffFormat
