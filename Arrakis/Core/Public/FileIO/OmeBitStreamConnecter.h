#pragma once

#include <vector>

#include "Core/Public/FileIO/OmeBitStream.h"
#include "Core/Public/UniquePtr.h"

class OmeBitStreamConnecter
{
  public:
    OmeBitStreamConnecter() = default;
    OmeBitStreamConnecter(std::vector<UniquePtr<OmeBitStream>>&& aStreams);

    void AddStream(UniquePtr<OmeBitStream>&& aStream);

  private:
    std::vector<UniquePtr<OmeBitStream>> mStreams;
};
