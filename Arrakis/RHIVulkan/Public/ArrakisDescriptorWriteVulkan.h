#pragma once

#include <set>
#include <tuple>
#include <vector>

#include "Core/Public/UniquePtr.h"
#include "RHI/Public/ArrakisDescriptorWrite.h"
#include "RHIVulkan/Private/ArrakisDeviceVulkan.h"

class ArrakisDescriptorWriteVulkan final : public ArrakisDescriptorWrite
{
  public:
    ArrakisDescriptorWriteVulkan(ArrakisDeviceVulkan* aDevice);

    void Add(const ArrakisDescriptorSet* aDescSet, const ArrakisBuffer* aBuffer) override;
    void Write() const override;
    void Clear() override;

    std::vector<uint32_t> getOffsets() const;

  private:
    using OffsetData = std::tuple<uint32_t, const ArrakisBuffer*>;

    ArrakisDeviceVulkan* mDevice;
    std::vector<VkWriteDescriptorSet> mWrites;
    std::vector<UniquePtr<VkDescriptorBufferInfo>> mBufferInfos;

    std::set<OffsetData> mOffsets;
};