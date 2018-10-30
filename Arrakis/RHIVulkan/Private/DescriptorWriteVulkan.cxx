#include "RHIVulkan/Public/DescriptorWriteVulkan.h"
#include "RHIVulkan/Public/BufferVulkan.h"
#include "RHIVulkan/Public/DescriptorSetVulkan.h"

DescriptorWriteVulkan::DescriptorWriteVulkan(DeviceVulkan* aDevice)
  : mDevice(aDevice) {
}

void DescriptorWriteVulkan::Add(const DescriptorSet* aDescSet,
                                       const Buffer* aBuffer) {
    const DescriptorSetVulkan* vSet =
      static_cast<const DescriptorSetVulkan*>(aDescSet);
    const BufferVulkan* vBufferVulkan = static_cast<const BufferVulkan*>(aBuffer);
    UniquePtr<VkDescriptorBufferInfo> vBufferInfo = makeUnique<VkDescriptorBufferInfo>();
    vBufferInfo->offset = 0;
    vBufferInfo->range = VK_WHOLE_SIZE;
    vBufferInfo->buffer = vBufferVulkan->getBuffer();
    mBufferInfos.push_back(std::move(vBufferInfo));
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
    vDescriptorWrite.pBufferInfo = mBufferInfos[mBufferInfos.size() - 1].get();
    mWrites.push_back(vDescriptorWrite);
}

void DescriptorWriteVulkan::Write() const {
    vkUpdateDescriptorSets(mDevice->GetDevice(), mWrites.size(), mWrites.data(), 0, nullptr);
}

void DescriptorWriteVulkan::Clear() {
    mWrites.clear();
    mBufferInfos.clear();
}

std::vector<uint32_t> DescriptorWriteVulkan::getOffsets() const {
    std::vector<uint32_t> vRet(mOffsets.size());
    std::fill(vRet.begin(), vRet.end(), 0);
    return vRet;
}