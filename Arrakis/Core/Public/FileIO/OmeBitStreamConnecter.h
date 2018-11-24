#pragma once

#include <vector>

#include "Core/Public/FileIO/OmeBitStream.h"
#include "Core/Public/FileIO/OmeByteVector.h"
#include "Core/Public/FileIO/OmeStream.h"
#include "Core/Public/UniquePtr.h"

/*
 * Functor is a callable, that returns the next stream
 */
template <typename Functor>
class OmeBitStreamConnecter final : public OmeStream<uint8_t>
{
  public:
    OmeBitStreamConnecter(Functor&& aFunc) : mFunc(std::move(aFunc)) { NextStream(); }

    bool Next() override;
    const uint8_t& Get() const override;

  protected:
  private:
    Functor mFunc;

    UniquePtr<OmeStream<uint8_t>> mNext;

    bool HasStream() const noexcept { return mNext != nullptr; }
    void NextStream() { mNext = mFunc(); }
};

template <typename Functor>
bool OmeBitStreamConnecter<Functor>::Next() {
    while (HasStream() && !mNext->Next())
        NextStream();
    return mNext != nullptr;
}

template <typename Functor>
const uint8_t& OmeBitStreamConnecter<Functor>::Get() const {
    return mNext->Get();
}
