#pragma once
#include <stdint.h>
#include <vector>
#include "RHI/Public/ArrakisFrameGraphMutableResource.h"

enum class ArrakisBufferType : uint8_t
{
    UNIFORM,
    STORAGE,
    TRANSFER_SRC,
    TRANSFER_DST,
    INDEX,
    VERTEX,
    INDIRECT,
    UNDEFINED
};

enum class ArrakisStorageDuration : uint8_t
{
    PERMANENT,
    TRANSIENT
};

struct ArrakisBufferBlock
{};

class ArrakisCommandBuffer;
template <typename T>
struct ArrakisBufferBlockContainer : public ArrakisBufferBlock
{
    using type = T;  //TODO: delegate up type
};

class ArrakisBuffer : public ArrakisFrameGraphResource
{
  public:
    ArrakisBuffer()
      : mSize(0),
        mType(ArrakisBufferType::UNDEFINED),
        mDescriptorCount(0),
        mDescriptorIndex(0),
        mBindingIndex(0),
        mLocation(0),
        ArrakisFrameGraphResource(sizeof(ArrakisBufferBlock)) {}

    //Storage buffer
    ArrakisBuffer(ArrakisBufferType& aType, const uint32_t& aDescriptorIndex,
                  const uint32_t& aBindingIndex, ArrakisBufferBlock* aBlock)
      : mSize(0),
        mType(aType),
        mDescriptorIndex(aDescriptorIndex),
        mBindingIndex(aBindingIndex),
        mDescriptorCount(0),
        mData(aBlock),
        mLocation(0) {}

    //Uniform buffer
    ArrakisBuffer(ArrakisBufferType& aType, const uint32_t aLocation, ArrakisBufferBlock* aBlock)
      : mSize(0),
        mType(aType),
        mDescriptorIndex(0),
        mBindingIndex(0),
        mDescriptorCount(0),
        mData(aBlock),
        mLocation(0) {}

    virtual void UploadData(const void* aSource, size_t aSize) = 0;
    virtual void DownloadData(void* aDestination, size_t aSize) const = 0;

    template <typename Type>
    void UploadType(const Type* aSource, size_t aCount) {
        UploadData(reinterpret_cast<const void*>(aSource), sizeof(Type) * aCount);
    }
    template <typename Type>
    void UploadType(const std::vector<Type>& aSource) {
        UploadType<Type>(aSource.data(), aSource.size());
    }

    template <typename Type>
    void DonwloadType(Type* aDestination, size_t aCount) {
        DownloadData(reinterpret_cast<void*>(aDestination), sizeof(Type) * aCount);
    }
    template <typename Type>
    void DonwloadType(std::vector<Type>& aDestination) {
        DonwloadType<Type>(aDestination.data(), aDestination.size());
    }

    //Size query and override is necessary
    const uint64_t& GetSize() const { return mSize; }

    virtual void Resize(ArrakisCommandBuffer* aCmdBuffer, uint64_t aSize) = 0;

    virtual void Create(uint64_t aSize) = 0;
    template <typename Type>
    void CreateForType(uint32_t aCount) {
        Create(aCount * sizeof(Type));
    }

    void Bind(const ArrakisBuffer* aBindTo) { mBoundBuffer = aBindTo; }

    bool HasOwnBuffer() const { return mBoundBuffer == nullptr; }

    //Type query and override is necessary
    const ArrakisBufferType& GetType() const { return mType; }

    void SetType(ArrakisBufferType&& aType) { mType = aType; }

    const uint32_t mDescriptorCount;
    const uint32_t mDescriptorIndex;
    const uint32_t mBindingIndex;
    const uint32_t mLocation;

  protected:
    uint64_t mSize;

    ArrakisBufferBlock* mData;

    ArrakisBufferType mType;

    ArrakisBuffer const* mBoundBuffer = nullptr;
};