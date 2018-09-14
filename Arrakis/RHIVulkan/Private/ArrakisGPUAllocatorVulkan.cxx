#include "RHIVulkan/Public/ArrakisGPUAllocatorVulkan.h"
#include <cassert>
#include <type_traits>
#include "RHIVulkan/Public/ArrakisMemoryVulkan.h"

#include <cstdio>  // only for warning output

//WTF?!?!?!
#undef max

ArrakisGPUAllocatorVulkan::ArrakisGPUAllocatorVulkan(const ArrakisDeviceVulkan* aDevice)
  : mDevice(aDevice) {
    const auto& vMemProperties = aDevice->getMemProperties();

    for (auto vHeap : vMemProperties.memoryHeaps) {
        if (!vHeap.size)
            continue;

        mHeaps.emplace_back(ArrakisHeap{vHeap.size, {}});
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

ArrakisGPUAllocatorVulkan::~ArrakisGPUAllocatorVulkan() {
}

uint32_t ArrakisGPUAllocatorVulkan::AllocateAPISpecific(uint32_t aMemoryType, uint32_t aSize,
                                                        uint32_t aAlignment, uint32_t aProperties) {
    using tMemType = ArrakisGPUAllocator::tMemType;
    using tHeapType = ArrakisGPUAllocator::tHeapIndex;

    VkResult U_ASSERT_ONLY vResult;

    VkMemoryAllocateInfo vMemoryInfo = {};
    vMemoryInfo.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
    vMemoryInfo.allocationSize = aSize + aAlignment;
    vMemoryInfo.memoryTypeIndex = ArrakisMemory::FindMemoryType(mDevice, aMemoryType, aProperties);

    VkDeviceMemory& vMemory = mMemory.emplace_back(VkDeviceMemory());
    vResult = vkAllocateMemory(mDevice->GetDevice(), &vMemoryInfo, nullptr, &vMemory);
    assert(vResult == VK_SUCCESS);

    auto vMemoryIndex = std::numeric_limits<uint32_t>::max();
    for (auto&& [vMemType, vHeapIndex] : mMemoryPager) {
<<<<<<< HEAD
        if (aProperties & vMemType) {
=======
        if (
          aMemoryType
          & vMemType) {  // == aMemoryType (the picked memory type should support all requested features)
>>>>>>> c35733a936d04f1c1c0ab6138b46e83f3f822bb7
            vMemoryIndex = vHeapIndex;
        }
    }

    if (vMemoryIndex != std::numeric_limits<uint32_t>::max()) {
        auto& vHeap = mHeaps[vMemoryIndex];

        vHeap.mSize = aSize + aAlignment;
        auto& vPages = vHeap.mPages;

        const uint32_t vMemory = reinterpret_cast<uint32_t>(mMemory.back());
        vPages.emplace_back(ArrakisPage{false, true, aMemoryType, vMemory, aSize, aSize});

        return vMemory;
    }

    assert(false);
}

uint32_t ArrakisGPUAllocatorVulkan::AllocateSmall() {
}

uint32_t ArrakisGPUAllocatorVulkan::AllocateNormal() {
}

uint32_t ArrakisGPUAllocatorVulkan::AllocateLarge() {
}