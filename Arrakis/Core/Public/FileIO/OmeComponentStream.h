#pragma once

#include <vector>

#include "Core/Public/FileIO/OmeBitStream.h"
#include "Core/Public/FileIO/OmeByteVector.h"
#include "Core/Public/UniquePtr.h"

class OmeComponentStream
{
  public:
    OmeComponentStream(const std::vector<uint64_t>& aComponentSizes, const size_t aCacheSize,
                       UniquePtr<OmeBitStream>&& aStream);
    OmeComponentStream(const std::vector<uint64_t>& aComponentSizes, const size_t aCacheSize,
                       std::vector<UniquePtr<OmeBitStream>>&& aStreams);

    // ~OmeComponentStream() = default;

  private:
    // in bits
    const std::vector<uint64_t> mComponentSizes;
    const size_t mCacheSize;
    const bool mPlanar;

    std::vector<UniquePtr<OmeBitStream>> mStreams;

    // std::vector<std::vector<>>
};
