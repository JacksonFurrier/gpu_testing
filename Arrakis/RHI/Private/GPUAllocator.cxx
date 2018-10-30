#include "RHI/Public/GPUAllocator.h"

#include <algorithm>
#include <cassert>
#include <mutex>

#include "Core/Public/PlatformUtil.h"

const uint32_t gPageSize = GetPageSize();

GPUAllocator::GPUAllocator() : mTLB(), mMemoryPager(), mHeaps() {
}

uint32_t GPUAllocator::Allocate(uint32_t aMemoryType, uint32_t aSize, uint32_t aAlignment,
                                       uint32_t aProperties) {
    uint32_t vResult = 0;

    std::lock_guard<std::mutex> vMutex();  // I am not sure about this
    auto vPageIt = std::find_if(mTLB.begin(), mTLB.end(), [=](const Page* aPage) {
        if (aPage == nullptr) {
            return false;
        }

        else if (aPage->mSize >= aSize + aAlignment) {
            return true;
        }
    });
    if (vPageIt != mTLB.end()) {  //how to connect vulkan with the external api?
        return (*vPageIt)->mMemory;
    }

    auto vMemory = mMemoryPager.find(aMemoryType);
    if (vMemory == mMemoryPager.end()) {
        vResult = AllocateAPISpecific(aMemoryType, aSize, aAlignment, aProperties);
    }

    assert(vResult != 0);
    return vResult;
}

void Deallocate(const uint32_t aHandle) {
}