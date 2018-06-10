#include "ArrakisMemoryVulkan.h"
#include <cassert>

#if defined(NDEBUG) && defined(__GNUC__)
    #define U_ASSERT_ONLY __attribute__((unused))
#else
    #define U_ASSERT_ONLY
#endif

ArrakisMemoryVulkan::ArrakisMemoryVulkan() : mMemory(nullptr)
{

}

void ArrakisMemoryVulkan::Allocate(const ArrakisDeviceVulkan* aDevice, uint64_t aSize, const std::vector<VkMemoryPropertyFlags>& aMemoryFlags,
                                   const VkDeviceSize* aOffset, const VkMemoryRequirements* aMemReq)
{

    //initial functionality
    VkResult U_ASSERT_ONLY vResult;

    VkMemoryAllocateInfo vMemoryInfo = {};
    vMemoryInfo.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
    vMemoryInfo.allocationSize = *aOffset + aMemReq->size + aMemReq.alignment; //hopefully this will work

    bool vMemoryFound = false;

    uint32_t vMemoryTypes = aMemReq->memoryTypeBits;

    for (uint32_t vIndex = 0; vIndex < aMemoryFlags.size(); vIndex++) {
        if ((vMemoryTypes & (1 << vIndex)) &&
            (aMemoryFlags[vIndex] & VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT) && //change this later
            (aMemoryFlags[vIndex] & VK_MEMORY_PROPERTY_HOST_COHERENT_BIT)) {
            vMemoryFound = true;
            vMemoryInfo.memoryTypeIndex = vIndex;
            break;
        }
    }
    assert(vMemoryFound);

    vResult = vkAllocateMemory(aDevice->GetDevice(), &vMemoryInfo, nullptr, &mMemory);
    assert(vResult == VK_SUCCESS);
}