#include "RHIVulkan/Public/GPUAllocatorVulkan.h"
#include <cassert>
#include <type_traits>
#include "RHIVulkan/Public/MemoryVulkan.h"

#include <cstdio>  // only for warning output

//WTF?!?!?!
#undef max

GPUAllocatorVulkan::GPUAllocatorVulkan(const DeviceVulkan* aDevice)
  : mDevice(aDevice) {
    const auto& vMemProperties = aDevice->getMemProperties();

    for (auto vHeap : vMemProperties.memoryHeaps) {
        if (!vHeap.size)
            continue;

        mHeaps.emplace_back(Heap{vHeap.size, {}});
    }

    for (const auto vMemory : vMemProperties.memoryTypes) {
        if (!vMemory.propertyFlags)
            continue;
        if (vMemory.heapIndex == 0xcdcdcdcd) {  //3452816845
            std::puts("invalid memory properties value (value ignored)");
            continue;
        }

        mMemoryPager.insert({vMemory.propertyFlags, vMemory.heapIndex});
    }
}

GPUAllocatorVulkan::~GPUAllocatorVulkan() {
}

uint32_t GPUAllocatorVulkan::AllocateAPISpecific(uint32_t aMemoryType, uint32_t aSize,
                                                        uint32_t aAlignment, uint32_t aProperties) {
    using tMemType = GPUAllocator::tMemType;
    using tHeapType = GPUAllocator::tHeapIndex;

    VkResult U_ASSERT_ONLY vResult;

    VkMemoryAllocateInfo vMemoryInfo = {};
    vMemoryInfo.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
    vMemoryInfo.allocationSize = aSize + aAlignment;
    vMemoryInfo.memoryTypeIndex = Memory::FindMemoryType(mDevice, aMemoryType, aProperties);

    VkDeviceMemory& vMemory = mMemory.emplace_back(VkDeviceMemory());
    vResult = vkAllocateMemory(mDevice->GetDevice(), &vMemoryInfo, nullptr, &vMemory);
    assert(vResult == VK_SUCCESS);

    auto vMemoryIndex = std::numeric_limits<uint32_t>::max();
    for (auto&& [vMemType, vHeapIndex] : mMemoryPager) {
        if (
          aMemoryType
          & vMemType) {  // == aMemoryType (the picked memory type should support all requested features)
            vMemoryIndex = vHeapIndex;
        }
    }

    if (vMemoryIndex != std::numeric_limits<uint32_t>::max()) {
        auto& vHeap = mHeaps[vMemoryIndex];

        vHeap.mSize = aSize + aAlignment;
        auto& vPages = vHeap.mPages;

        const uint64_t vMemory = reinterpret_cast<uint64_t>(mMemory.back());
        vPages.emplace_back(Page{false, true, aMemoryType, vMemory, aSize, aSize});

        return vMemory;
    }

    assert(false);
}

uint32_t GPUAllocatorVulkan::AllocateSmall() {
}

uint32_t GPUAllocatorVulkan::AllocateNormal() {
}

uint32_t GPUAllocatorVulkan::AllocateLarge() {
}