#include "RHI/Public/GPUAllocator.h"
#include "RHIVulkan/Private/DeviceVulkan.h"

class GPUAllocatorVulkan final : public GPUAllocator
{
  public:
    GPUAllocatorVulkan(const DeviceVulkan* aDevice);
    ~GPUAllocatorVulkan();

  private:
    virtual uint64_t AllocateAPISpecific(uint32_t aMemoryType, uint32_t aSize, uint32_t aAlignment,
                                         uint32_t aProperties) override;
    uint32_t AllocateSmall() override;
    uint32_t AllocateNormal() override;
    uint32_t AllocateLarge() override;

    std::vector<VkDeviceMemory> mMemory;
    const DeviceVulkan* mDevice;
};
