#include "RHIVulkan/Public/ArrakisDescriptorWriteVulkan.h"
#include "RHIVulkan/Public/ArrakisBufferVulkan.h"
#include "RHIVulkan/Public/ArrakisDescriptorSetVulkan.h"

ArrakisDescriptorWriteVulkan::ArrakisDescriptorWriteVulkan(ArrakisDeviceVulkan* aDevice)
  : mDevice(aDevice) {
}

void ArrakisDescriptorWriteVulkan::Add(const ArrakisDescriptorSet* aDescSet,
                                       const ArrakisBuffer* aBuffer) {
    const ArrakisDescriptorSetVulkan* vSet =
      static_cast<const ArrakisDescriptorSetVulkan*>(aDescSet);
    const ArrakisBufferVulkan* vBufferVulkan = static_cast<const ArrakisBufferVulkan*>(aBuffer);
    VkDescriptorBufferInfo* vBufferInfo = new VkDescriptorBufferInfo{};
    vBufferInfo->offset = 0;
    vBufferInfo->range = VK_WHOLE_SIZE;
    vBufferInfo->buffer = vBufferVulkan->getBuffer();
    mBufferInfos.push_back(vBufferInfo);
    VkWriteDescriptorSet vDescriptorWrite = {};
    vDescriptorWrite.sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
    vDescriptorWrite.dstSet = vSet->getSet();
    vDescriptorWrite.dstBinding = vBufferVulkan->mBindingIndex;
    vDescriptorWrite.dstArrayElement = 0;
    vDescriptorWrite.descriptorCount = 1;
    vDescriptorWrite.descriptorType = vBufferVulkan->getDescriptorType();
    if (vDescriptorWrite.descriptorType == VK_DESCRIPTOR_TYPE_STORAGE_BUFFER_DYNAMIC
        || VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER_DYNAMIC) {
        mOffsets.insert(OffsetData{vDescriptorWrite.dstBinding, aBuffer});
    }
    vDescriptorWrite.pImageInfo = VK_NULL_HANDLE;
    vDescriptorWrite.pTexelBufferView = VK_NULL_HANDLE;
    vDescriptorWrite.pBufferInfo = mBufferInfos[mBufferInfos.size() - 1];
    mWrites.push_back(vDescriptorWrite);
}

void ArrakisDescriptorWriteVulkan::Write() const {
    vkUpdateDescriptorSets(mDevice->GetDevice(), mWrites.size(), mWrites.data(), 0, nullptr);
}

void ArrakisDescriptorWriteVulkan::Clear() {
    for (auto& itr : mBufferInfos) {
        delete itr;
    }
    mWrites.clear();
    mBufferInfos.clear();
}

std::vector<uint32_t> ArrakisDescriptorWriteVulkan::getOffsets() const {
    std::vector<uint32_t> vRet(mOffsets.size());
    std::fill(vRet.begin(), vRet.end(), 0);
    return vRet;
}