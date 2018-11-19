#include "Core/Public/FileIO/OmeComponentStream.h"

OmeComponentStream::OmeComponentStream(const std::vector<uint64_t>& aComponentSizes,
                                       const size_t aCacheSize, UniquePtr<OmeBitStream>&& aStream)
  : mComponentSizes(aComponentSizes), mCacheSize(aCacheSize), mPlanar(false) {
    mStreams.push_back(std::move(aStream));
}

OmeComponentStream::OmeComponentStream(const std::vector<uint64_t>& aComponentSizes,
                                       const size_t aCacheSize,
                                       std::vector<UniquePtr<OmeBitStream>>&& aStreams)
  : mComponentSizes(aComponentSizes),
    mCacheSize(aCacheSize),
    mPlanar(true),
    mStreams(std::move(aStreams)) {
}
