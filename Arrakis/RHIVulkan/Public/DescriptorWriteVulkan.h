#pragma once

#include <set>
#include <tuple>
#include <vector>

#include "Core/Public/UniquePtr.h"
#include "RHI/Public/DescriptorWrite.h"
#include "RHIVulkan/Private/DeviceVulkan.h"

class DescriptorWriteVulkan final : public DescriptorWrite
{
  public:
    DescriptorWriteVulkan(DeviceVulkan* aDevice);

    void Add(const DescriptorSet* aDescSet, const Buffer* aBuffer) override;
    void Write() const override;
    void Clear() override;

    std::vector<uint32_t> getOffsets() const;

  private:
    using OffsetData = std::tuple<uint32_t, const Buffer*>;

    DeviceVulkan* mDevice;
    std::vector<VkWriteDescriptorSet> mWrites;
    std::vector<UniquePtr<VkDescriptorBufferInfo>> mBufferInfos;

    std::set<OffsetData> mOffsets;
};