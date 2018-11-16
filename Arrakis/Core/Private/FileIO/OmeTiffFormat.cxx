#include "Core/Public/FileIO/OmeTiffFormat.h"

#include <cassert>

namespace OmeTiffFormat
{
uint32_t ReadInt(std::istream& aIn, const OmeTiffByteOrder aOrder, uint8_t aLength) {
    //TODO test this
    uint32_t vRet = 0;
    uint8_t vByte = 0;
    for (uint8_t i = 0; i < aLength; ++i) {
        aIn.read(reinterpret_cast<char*>(&vByte), 1);
        vRet = aOrder == MM ? (vRet << 8) + vByte : vRet + (vByte << (i * 8));
        if (aIn.fail())
            std::cout << errno << std::endl;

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
    const uint16_t vMeaningOfLife = static_cast<uint16_t>(ReadInt(aIn, vRet.mByteOrder, 2));
    assert(vMeaningOfLife == 42);
    vRet.mOffsetOfFirstIFD = ReadInt(aIn, vRet.mByteOrder, 4);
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
        default:
            assert(false);
    }
}

DirectoryEntry ReadDirectoryEntry(std::istream& aIn, const OmeTiffByteOrder aOrder) {
    DirectoryEntry vRet;
    vRet.mTag = static_cast<uint16_t>(ReadInt(aIn, aOrder, 2));
    uint16_t vType = static_cast<uint16_t>(ReadInt(aIn, aOrder, 2));
    if (vType > 12 || vType == 0) {
        // assert(false);
        ReadInt(aIn, aOrder, 8);
        vRet.mType = UNDEFINED;
        vRet.mCount = 0;
        vRet.mOffset = 0;
        std::cerr << "Unknown field (" << vType << ") at offset: " << aIn.tellg() << std::endl;
        return vRet;
    }
    reinterpret_cast<uint16_t&>(vRet.mType) = vType;

    vRet.mCount = ReadInt(aIn, aOrder, 4);
    const uint32_t vSize = getDataSize(vRet.mType);
    const uint32_t vLength = vRet.mCount * vSize;
    if (vLength > 4) {
        vRet.mOffset = ReadInt(aIn, aOrder, 4);
    }
    else {
        for (uint32_t i = 0; i < vRet.mCount; ++i) {
            switch (vRet.mType) {
                case BYTE:
                    vRet.mBytes[i] = static_cast<uint8_t>(ReadInt(aIn, aOrder, vSize));
                    break;
                case ASCII:
                    vRet.mASCII[i] = static_cast<int8_t>(ReadInt(aIn, aOrder, vSize));
                    break;
                case SHORT:
                    vRet.mShorts[i] = static_cast<uint16_t>(ReadInt(aIn, aOrder, vSize));
                    break;
                case LONG:
                    vRet.mLong = ReadInt(aIn, aOrder, vSize);
                    break;
                case SBYTE:
                    vRet.mSBytes[i] = static_cast<int8_t>(ReadInt(aIn, aOrder, vSize));
                    break;
                case UNDEFINED:
                    vRet.mUndefined[i] = static_cast<int8_t>(ReadInt(aIn, aOrder, vSize));
                    break;
                case SSHORT:
                    vRet.mSShorts[i] = static_cast<int16_t>(ReadInt(aIn, aOrder, vSize));
                    break;
                case SLONG:
                    vRet.mSLong = static_cast<int32_t>(ReadInt(aIn, aOrder, vSize));
                    break;
                case FLOAT:
                    // TODO is this machine IEEE standard?
                    reinterpret_cast<uint32_t&>(vRet.mFloat) = ReadInt(aIn, aOrder, vSize);
                    break;
                case RATIONAL:
                    // This should not happen
                    assert(false);
                case SRATIONAL:
                    // This should not happen
                    assert(false);
                case DOUBLE:
                    // This should not happen
                    assert(false);
            }
        }
        if (vLength < 4)
            ReadInt(aIn, aOrder, 4 - vLength);
    }
    return vRet;
}

IFD ReadIFD(std::istream& aIn, const OmeTiffByteOrder aOrder, uint32_t aOffset) {
    aIn.seekg(aOffset);
    IFD vRet;

    vRet.mNum = static_cast<uint16_t>(ReadInt(aIn, aOrder, 2));
    vRet.mEntries.resize(vRet.mNum);
    for (uint32_t i = 0; i < vRet.mNum; ++i) {
        vRet.mEntries[i] = ReadDirectoryEntry(aIn, aOrder);
    }
    vRet.mOffset = ReadInt(aIn, aOrder, 4);
    assert(!aIn.fail());

    return vRet;
}
}  // namespace OmeTiffFormat
