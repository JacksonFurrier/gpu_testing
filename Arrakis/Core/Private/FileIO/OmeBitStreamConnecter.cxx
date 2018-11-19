#include "Core/Public/FileIO/OmeBitStreamConnecter.h"

OmeBitStreamConnecter::OmeBitStreamConnecter(std::vector<UniquePtr<OmeBitStream>>&& aStreams)
  : mStreams(std::move(aStreams)) {
}

void OmeBitStreamConnecter::AddStream(UniquePtr<OmeBitStream>&& aStream) {
    mStreams.push_back(std::move(aStream));
}