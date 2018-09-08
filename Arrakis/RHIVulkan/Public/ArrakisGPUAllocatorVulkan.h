#include "RHI/Public/ArrakisGPUAllocator.h"
#include "RHIVulkan/Private/ArrakisDeviceVulkan.h"

class ArrakisGPUAllocatorVulkan final : public ArrakisGPUAllocator
{
  public:
    ArrakisGPUAllocatorVulkan(const ArrakisDeviceVulkan* aDevice);
    ~ArrakisGPUAllocatorVulkan();

  private:
    virtual uint32_t AllocateAPISpecific(uint32_t aMemoryType, uint32_t aSize, uint32_t aAlignment,
                                         uint32_t aProperties) override;
    uint32_t AllocateSmall() override;
    uint32_t AllocateNormal() override;
    uint32_t AllocateLarge() override;

    std::vector<VkDeviceMemory> mMemory;
    const ArrakisDeviceVulkan* mDevice;
};
