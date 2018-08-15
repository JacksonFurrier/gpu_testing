#pragma once

#include "ArrakisDescriptorWrite.h"
#include <vector>
#include "ArrakisDeviceVulkan.h"

class ArrakisDescriptorWriteVulkan final : public ArrakisDescriptorWrite {
public:
    ArrakisDescriptorWriteVulkan(ArrakisDeviceVulkan* aDevice);

    void Add(const ArrakisDescriptorSet *aDescSet, const ArrakisBuffer *aBuffer) override;
    void Write() const override;
    void Clear() override;
private:
    ArrakisDeviceVulkan* mDevice;
    std::vector<VkWriteDescriptorSet> mWrites;
    std::vector<VkDescriptorBufferInfo*> mBufferInfos;
};