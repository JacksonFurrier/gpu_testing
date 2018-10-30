#pragma once
#include <stdint.h>
#include <vector>
#include "RHI/Public/FrameGraphMutableResource.h"

enum class BufferType : uint8_t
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

enum class StorageDuration : uint8_t
{
    PERMANENT,
    TRANSIENT
};

struct BufferBlock
{};

class CommandBuffer;
template <typename T>
struct BufferBlockContainer : public BufferBlock
{
    using type = T;  //TODO: delegate up type
};

class Buffer : public FrameGraphResource
{
  public:
    Buffer()
      : mSize(0),
        mType(BufferType::UNDEFINED),
        mDescriptorCount(0),
        mDescriptorIndex(0),
        mBindingIndex(0),
        mLocation(0),
        FrameGraphResource(sizeof(BufferBlock)) {}

    //Storage buffer
    Buffer(BufferType& aType, const uint32_t& aDescriptorIndex,
                  const uint32_t& aBindingIndex, BufferBlock* aBlock)
      : mSize(0),
        mType(aType),
        mDescriptorIndex(aDescriptorIndex),
        mBindingIndex(aBindingIndex),
        mDescriptorCount(0),
        mData(aBlock),
        mLocation(0) {}

    //Uniform buffer
    Buffer(BufferType& aType, const uint32_t aLocation, BufferBlock* aBlock)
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

    virtual void Resize(CommandBuffer* aCmdBuffer, uint64_t aSize) = 0;

    virtual void Create(uint64_t aSize) = 0;
    template <typename Type>
    void CreateForType(uint32_t aCount) {
        Create(aCount * sizeof(Type));
    }

    void Bind(const Buffer* aBindTo) { mBoundBuffer = aBindTo; }

    bool HasOwnBuffer() const { return mBoundBuffer == nullptr; }

    //Type query and override is necessary
    const BufferType& GetType() const { return mType; }

    void SetType(BufferType&& aType) { mType = aType; }

    const uint32_t mDescriptorCount;
    const uint32_t mDescriptorIndex;
    const uint32_t mBindingIndex;
    const uint32_t mLocation;

  protected:
    uint64_t mSize;

    BufferBlock* mData;

    BufferType mType;

    Buffer const* mBoundBuffer = nullptr;
};