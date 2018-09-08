#pragma once

#include <stdint.h>
#include <array>
#include <unordered_map>
#include <vector>

#include "RHI/export.h"

struct ArrakisPage
{
    //ArrakisPage() : mBytesUsed(0), mFree(false), mAllocated(false) {}\

    bool mFree;
    bool mAllocated;

    uint32_t mMemoryType;
    uint32_t mMemory;
    uint32_t mBytesUsed;
    uint32_t mSize;
};

struct ArrakisHeap
{
    uint64_t mSize;
    std::vector<ArrakisPage> mPages;
};

class ARRAKISRHI_EXPORT ArrakisGPUAllocator
{
  public:
    using tMemType = uint32_t;
    using tHeapIndex = uint32_t;

    ArrakisGPUAllocator();
    ~ArrakisGPUAllocator() = default;

    uint32_t Allocate(uint32_t aMemoryType, uint32_t aSize, uint32_t aAlignment,
                      uint32_t aProperties);
    void Deallocate(const uint32_t aHandle);

    void Map();    //TODO
    void UnMap();  //TODO

  protected:
    //specific sized allocations

    virtual uint32_t AllocateAPISpecific(uint32_t aMemoryType, uint32_t aSize, uint32_t aAlignment,
                                         uint32_t aProperties) = 0;

    virtual uint32_t AllocateSmall() = 0;
    virtual uint32_t AllocateNormal() = 0;
    virtual uint32_t AllocateLarge() = 0;

    std::array<ArrakisPage*, 8> mTLB;  //decide size for laters
    std::vector<ArrakisHeap> mHeaps;
    std::unordered_map<tMemType, tHeapIndex> mMemoryPager;
};