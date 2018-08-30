#include "RHIVulkan/Public/ArrakisDynamicRHIVulkan.h"

#include "RHIVulkan/Public/ArrakisBufferVulkan.h"
#include "RHIVulkan/Public/ArrakisCommandBufferVulkan.h"
#include "RHIVulkan/Public/ArrakisCommandQueueVulkan.h"
#include "RHIVulkan/Public/ArrakisDescriptorPoolVulkan.h"
#include "RHIVulkan/Public/ArrakisDescriptorSetLayoutVulkan.h"
#include "RHIVulkan/Public/ArrakisDescriptorSetVulkan.h"
#include "RHIVulkan/Public/ArrakisDescriptorWriteVulkan.h"
#include "RHIVulkan/Public/ArrakisPipelineLayoutVulkan.h"
#include "RHIVulkan/Public/ArrakisPipelineVulkan.h"
#include "RHIVulkan/Public/ArrakisQueueManagerVulkan.h"
#include "RHIVulkan/Public/ArrakisRHIContextVulkan.h"
#include "RHIVulkan/Public/ArrakisRenderContextVulkan.h"
#include "RHIVulkan/Public/ArrakisShaderStageInfoVulkan.h"
#include "RHIVulkan/Public/ArrakisWindowVulkan.h"

ArrakisDynamicRHIVulkan::ArrakisDynamicRHIVulkan()
  : mInstance(),
    mInstanceExtensions(),
    mInstanceLayers(),
    mViewports(),
    mDevices(),
    mDevice(nullptr),
    mApplicationName(),
    mPresentCount(0) {
}

void ArrakisDynamicRHIVulkan::RHICreateSmaplerState() {
}

void ArrakisDynamicRHIVulkan::RHICreateRasterizerState() {
}

void ArrakisDynamicRHIVulkan::RHICreateBlendState() {
}

void ArrakisDynamicRHIVulkan::RHIDepthStencilState() {
}

void ArrakisDynamicRHIVulkan::RHICreateVertexShader() {
}

void ArrakisDynamicRHIVulkan::RHICreateTessControlShader() {
}

void ArrakisDynamicRHIVulkan::RHICreateTessEvalShader() {
}

void ArrakisDynamicRHIVulkan::RHICreateGeometryShader() {
}

void ArrakisDynamicRHIVulkan::RHICreatePixelShader() {
}

void ArrakisDynamicRHIVulkan::RHICreateFragmentShader() {
}

void ArrakisDynamicRHIVulkan::RHICreateComputeShader() {
}

void ArrakisDynamicRHIVulkan::RHICreateComputeFence() {
}

void ArrakisDynamicRHIVulkan::RHICreateGraphicsPipelineState() {
}

void ArrakisDynamicRHIVulkan::RHICreateIndexBuffer() {
}

void ArrakisDynamicRHIVulkan::RHICreateVertexBuffer() {
}

void ArrakisDynamicRHIVulkan::RHICreateSampler() {
}

void ArrakisDynamicRHIVulkan::RHICreateTexture() {
}

void ArrakisDynamicRHIVulkan::RHICreateTexture3D() {
}

void ArrakisDynamicRHIVulkan::RHICreateTexture2D() {
}

void ArrakisDynamicRHIVulkan::RHICreateTexture2DArray() {
}

void ArrakisDynamicRHIVulkan::RHICreateShaderResourceView() {
}

void ArrakisDynamicRHIVulkan::RHIUpdateTexture2D() {
}

void ArrakisDynamicRHIVulkan::RHIUpdateTexture3D() {
}

ArrakisWindow* ArrakisDynamicRHIVulkan::RHICreateWindow(uint32_t aWidth, uint32_t aHeight,
                                                        const char* aTitle, void* aWindow) {
    return new ArrakisWindowVulkan(aTitle, aWidth, aHeight);
}

void ArrakisDynamicRHIVulkan::RHIResizeViewport() {
}

ArrakisRHIContext* ArrakisDynamicRHIVulkan::RHISetContext(ArrakisWindow* aWindow) {
    auto vRenderContext = RHIGetDefaultContext();
    auto* vContext = new ArrakisRHIContextVulkan(vRenderContext);
    aWindow->mContext = vContext;
    vRenderContext->RHISetSurface(aWindow);
    return vContext;
}

ArrakisQueueManager* ArrakisDynamicRHIVulkan::RHIRetriveQueueManager() {
    return mDevice->GetQueueManager();
}

void ArrakisDynamicRHIVulkan::RHISuspendRendering() {
}

void ArrakisDynamicRHIVulkan::RHIResumeRendering() {
}

bool ArrakisDynamicRHIVulkan::RHIIsRenderingSuspended() {
    return false;
}
ArrakisDescriptorSet* ArrakisDynamicRHIVulkan::RHICreateDescriptorSet(
  const ArrakisDescriptorPool* aPool, const ArrakisDescriptorSetLayout* aLayout,
  const uint32_t aCount) {
    return new ArrakisDescriptorSetVulkan(
      mDevice, static_cast<const ArrakisDescriptorPoolVulkan*>(aPool),
      static_cast<const ArrakisDescriptorSetLayoutVulkan*>(aLayout), aCount);
}

ArrakisDescriptorSetLayout* ArrakisDynamicRHIVulkan::RHICreateDescriptorSetLayout(
  const uint32_t aBindingCount, const std::vector<ArrakisBufferType> aTypes,
  const ArrakisShaderStage aStage) {
    return new ArrakisDescriptorSetLayoutVulkan(mDevice, aTypes, aBindingCount, aStage);
}

ArrakisDescriptorPool* ArrakisDynamicRHIVulkan::RHICreateDescriptorPool(const uint32_t aSize) {
    return new ArrakisDescriptorPoolVulkan(mDevice, aSize);
}

void ArrakisDynamicRHIVulkan::RHICreateBuffer(const ArrakisBuffer& aBuffer, uint64_t aSize) {
    //do nothing;
}

ArrakisBuffer* ArrakisDynamicRHIVulkan::RHICreateBuffer(const ArrakisBufferType& aType,
                                                        const uint32_t& aDescriptorIndex,
                                                        const uint32_t& aBindingIndex,
                                                        ArrakisBufferBlock* aBlock,
                                                        uint64_t aSize) {
    return new ArrakisBufferVulkan(mDevice, aType, aDescriptorIndex, aBindingIndex, aBlock, aSize);
}

ArrakisBuffer* ArrakisDynamicRHIVulkan::RHICreateUniformBuffer(const ArrakisBufferType& aType,
                                                               const uint32_t& aLocation,
                                                               ArrakisBufferBlock* aBlock,
                                                               uint64_t aSize) {
    return new ArrakisBufferVulkan(mDevice, aType, aLocation, aBlock, aSize);
}

ArrakisPipelineLayout* ArrakisDynamicRHIVulkan::RHICreatePipelineLayout(
  ArrakisDescriptorSetLayout* aLayout) {
    return new ArrakisPipelineLayoutVulkan(mDevice,
                                           static_cast<ArrakisDescriptorSetLayoutVulkan*>(aLayout));
}

ArrakisPipelineLayout* ArrakisDynamicRHIVulkan::RHICreatePipelineLayout(
  std::vector<ArrakisDescriptorSetLayout*> aLayouts) {
    std::vector<ArrakisDescriptorSetLayoutVulkan*> vLayouts;  //really dodgy
    for (auto layout : aLayouts)
        vLayouts.push_back(static_cast<ArrakisDescriptorSetLayoutVulkan*>(layout));

    return new ArrakisPipelineLayoutVulkan(mDevice, vLayouts);
}

ArrakisShaderStageInfo* ArrakisDynamicRHIVulkan::RHICreateShaderStage(
  const ArrakisShaderTransformed* aShader) {
    return new ArrakisShaderStageInfoVulkan(mDevice, aShader);
}

ArrakisShaderStageInfo* ArrakisDynamicRHIVulkan::RHICreateShaderStage(const char* aSrcPath) {
    return new ArrakisShaderStageInfoVulkan(mDevice, aSrcPath);
}

ArrakisShaderStageInfo* ArrakisDynamicRHIVulkan::RHICreateShaderStage(
  std::vector<uint32_t>& aSPIRSource) {
    return new ArrakisShaderStageInfoVulkan(mDevice, aSPIRSource);
}

void ArrakisDynamicRHIVulkan::RHICreateRenderPass() {
}

void ArrakisDynamicRHIVulkan::RHIGetSupportResolution() {
}

void ArrakisDynamicRHIVulkan::RHIExecuteCommandList() {
}

ArrakisComputeContext* ArrakisDynamicRHIVulkan::RHIGetDefaultComputeContext() {
    return nullptr;
}

ArrakisRenderContext* ArrakisDynamicRHIVulkan::RHIGetDefaultContext() {
    return new ArrakisRenderContextVulkan(this);
}

ArrakisPipeline* ArrakisDynamicRHIVulkan::RHICreatePipeline(
  ArrakisRHIContext* aContext, ArrakisPipeline::PipelineType aType, ArrakisPipelineLayout* aLayout,
  const std::vector<ArrakisShaderStageInfo*>& aInfo) {
    std::vector<ArrakisShaderStageInfoVulkan*> vStages;  //really dodgy
    for (auto layout : aInfo)
        vStages.push_back(static_cast<ArrakisShaderStageInfoVulkan*>(layout));
    return new ArrakisPipelineVulkan(mDevice, aContext, aType,
                                     static_cast<ArrakisPipelineLayoutVulkan*>(aLayout), vStages);
}

ArrakisDescriptorWrite* ArrakisDynamicRHIVulkan::RHICreateDescriptorWrite() {
    return new ArrakisDescriptorWriteVulkan(mDevice);
}

ArrakisCommandBuffer* ArrakisDynamicRHIVulkan::RHICreateCommandBuffer(ArrakisCommandQueue* aQueue) {
    return new ArrakisCommandBufferVulkan(mDevice, static_cast<ArrakisCommandQueueVulkan*>(aQueue));
}