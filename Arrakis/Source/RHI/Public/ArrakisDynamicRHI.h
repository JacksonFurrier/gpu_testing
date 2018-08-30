#pragma once
#include <arrakisrhi_export.h>

#include "ArrakisBuffer.h"
// #include "ArrakisCommandBuffer.h"
// #include "ArrakisDescriptorPool.h"
// #include "ArrakisDescriptorSet.h"
// #include "ArrakisDescriptorSetLayout.h"
// #include "ArrakisDescriptorWrite.h"
#include "ArrakisPipeline.h"
// #include "ArrakisPipelineLayout.h"
#include "ArrakisShaderTransformed.h"

#include <vector>

//Interface
class ARRAKISRHI_NO_EXPORT ArrakisComputeContext
{
  public:
    virtual ~ArrakisComputeContext() = default;

    //setting execution, ordering, organizing
    virtual void RHIWaitComputeFence() = 0;
    virtual void RHISetComputeShader() = 0;
    virtual void RHIDispatchComputeShader(uint32_t aGroupSizeX, uint32_t aGroupSizeY,
                                          uint32_t aGroupSizeZ) const = 0;
    virtual void RHIDispatchIndirectComputeShader() = 0;

    //setting resources
    virtual void RHISetShaderTexture() = 0;
    virtual void RHISetShaderSampler() = 0;
    virtual void RHISetShaderBuffer() = 0;
    virtual void RHISetShaderParameter() = 0;

    //setting events, queues etc.
    virtual void RHIPushEvent() = 0;
    virtual void RHIPopEvent() = 0;
    virtual void RHISubmitCommandsHint() = 0;  //submission of command buffer to the GPU
};

class ArrakisWindow;
class ArrakisQueueManager;
class ArrakisCommandQueue;
class ArrakisBuffer;
class ArrakisCommandBuffer;

//Interface
class ArrakisRenderContext : public ArrakisComputeContext
{
  public:
    virtual ~ArrakisRenderContext() = default;

    /*
     * Additional stuff for rendering context
     * 
     */

    //Resource and viewport settings
    virtual void RHISetMultipleViewports() = 0;  //TODO:  VR/AR
    virtual void RHICopyToResolveTarget() = 0;   // Explicitly resolves from readable -> writable
    virtual void
      RHITransitionResources() = 0;  // Explicit transition from Gfx -> Gfx and Gfx -> Compute

    // For rendering and some interactions with compute
    virtual void RHIBeginFrame() = 0;
    virtual void RHIEndFrame() = 0;
    virtual void RHIBeginScene() = 0;
    virtual void RHIEndScene() = 0;

    //Mutli gpu functionality
    virtual void RHIBeginUpdateMultiFrameResource() {
        //empty
    }

    virtual void RHIEndUpdateMultiFrameResource() {
        //empty
    }

    //data caching and traffic
    virtual void RHISetStreamSource() = 0;
    virtual void RHISetRasterizerState() = 0;

    virtual void RHISetViewPort() = 0;
    virtual void RHISetStereoViewport() = 0;  //TODO: VR/AR
    virtual void SetScissorRect() = 0;

    virtual void RHISetDepthStencilState() = 0;

    virtual void RHISetBlendState() = 0;
    virtual void RHISetBlendFactor() = 0;

    //additional settings
    virtual void RHISetShaderResourceViewParameter() = 0;

    //setting render targets
    virtual void RHISetRenderTargets() = 0;
    virtual void RHISetRenderTarget() = 0;  //Do we really need this?

    virtual void RHISetRenderTargetsAndClear() = 0;
    virtual void RHISetRenderTargetAndClear() = 0;

    //target setting functions
    virtual void RHIBindClearMRTValues() = 0;

    //drawing commands
    virtual void RHIDrawPrimitive() = 0;
    virtual void RHIDrawPrimitiveIndirect() = 0;
    virtual void RHIDrawIndexedIndirect() = 0;
    virtual void RHIDrawIndexedPrimitive() = 0;
    virtual void RHIDrawIndexedPrimitiveIndirect() = 0;
    virtual void RHIDrawTriangleList(uint32_t aTriangleCount, ArrakisBuffer* aBuffer) = 0;
    virtual void RHISetSurface(ArrakisWindow* aWindow) = 0;
    virtual void RHISetPipeline(ArrakisPipeline* aPipeliner) = 0;

    virtual ArrakisCommandQueue* RHIGetGlobalComputeQueue() const = 0;
    virtual ArrakisCommandBuffer* RHIGetFrameCommandBuffer() const = 0;

    //and further more useless functionality...
};

class ArrakisWindow;
class ArrakisShaderStageInfo;
class ArrakisPipeline;
class ArrakisRHIContext;
class ArrakisDescriptorPool;
class ArrakisDescriptorSet;
class ArrakisDescriptorSetLayout;
class ArrakisDescriptorWrite;
class ArrakisPipelineLayout;
class ArrakisShaderTransformed;

//Huge interface
class ARRAKISRHI_EXPORT ArrakisDynamicRHI
{
  public:
    virtual ~ArrakisDynamicRHI() {}

    virtual void RHIInit(ArrakisWindow* aWindow) = 0;
    virtual void RHIPostInit() {}
    virtual void RHIShutdown() = 0;

    virtual void RHICreateSmaplerState() = 0;
    virtual void RHICreateRasterizerState() = 0;
    virtual void RHICreateBlendState() = 0;
    virtual void RHIDepthStencilState() = 0;

    virtual void RHICreateVertexShader() = 0;
    virtual void RHICreateTessControlShader() = 0;
    virtual void RHICreateTessEvalShader() = 0;
    virtual void RHICreateGeometryShader() = 0;
    virtual void RHICreatePixelShader() = 0;
    virtual void RHICreateFragmentShader() = 0;

    virtual void RHICreateComputeShader() = 0;
    virtual void RHICreateComputeFence() = 0;

    virtual void RHICreateGraphicsPipelineState() = 0;

    virtual void RHICreateBuffer(const ArrakisBuffer& aBuffer, uint64_t aSize = 0) = 0;

    virtual ArrakisDescriptorSet* RHICreateDescriptorSet(const ArrakisDescriptorPool* aPool,
                                                         const ArrakisDescriptorSetLayout* aLayout,
                                                         const uint32_t aCount) = 0;
    virtual ArrakisDescriptorSetLayout* RHICreateDescriptorSetLayout(
      const uint32_t aDescriptorCount, const std::vector<ArrakisBufferType> aTypes,
      const ArrakisShaderStage aStage) = 0;
    virtual ArrakisDescriptorPool* RHICreateDescriptorPool(const uint32_t aSize) = 0;
    virtual ArrakisDescriptorWrite* RHICreateDescriptorWrite() = 0;

    virtual ArrakisBuffer* RHICreateBuffer(const ArrakisBufferType& aType,
                                           const uint32_t& aDescriptorIndex,
                                           const uint32_t& aBindingIndex,
                                           ArrakisBufferBlock* aBlock, uint64_t aSize = 0) = 0;

    virtual ArrakisBuffer* RHICreateUniformBuffer(const ArrakisBufferType& aType,
                                                  const uint32_t& aLocation,
                                                  ArrakisBufferBlock* aBlock,
                                                  uint64_t aSize = 0) = 0;

    virtual ArrakisCommandBuffer* RHICreateCommandBuffer(ArrakisCommandQueue* aQueue) = 0;

    virtual ArrakisPipelineLayout* RHICreatePipelineLayout(ArrakisDescriptorSetLayout* aLayout) = 0;
    virtual ArrakisPipelineLayout* RHICreatePipelineLayout(
      std::vector<ArrakisDescriptorSetLayout*> aLayouts) = 0;

    virtual ArrakisShaderStageInfo* RHICreateShaderStage(
      const ArrakisShaderTransformed* aShader) = 0;
    virtual ArrakisShaderStageInfo* RHICreateShaderStage(const char* aSrcPath) = 0;
    virtual ArrakisShaderStageInfo* RHICreateShaderStage(
      std::vector<uint32_t>& aSPIRSource) = 0;  //later-on

    virtual ArrakisQueueManager* RHIRetriveQueueManager() = 0;

    virtual ArrakisPipeline* RHICreatePipeline(
      ArrakisRHIContext* aContext, ArrakisPipeline::PipelineType aType,
      ArrakisPipelineLayout* aLayout, const std::vector<ArrakisShaderStageInfo*>& aInfo) = 0;
    virtual void RHICreateRenderPass() = 0;

    virtual void RHICreateIndexBuffer() = 0;
    virtual void RHICreateVertexBuffer() = 0;  //copy, transfer etc...
    virtual void RHICreateSampler() = 0;

    virtual void RHICreateTexture() = 0;
    virtual void RHICreateTexture3D() = 0;
    virtual void RHICreateTexture2D() = 0;
    virtual void RHICreateTexture2DArray() = 0;

    virtual void RHICreateShaderResourceView() = 0;

    virtual void RHIUpdateTexture2D() = 0;
    virtual void RHIUpdateTexture3D() = 0;

    virtual ArrakisWindow* RHICreateWindow(uint32_t aWidth, uint32_t aHeight, const char* aTitle,
                                           void* aWindow) = 0;
    virtual void RHIResizeViewport() = 0;  //add functionality for pixel format
    virtual ArrakisRHIContext* RHISetContext(ArrakisWindow* aWindow) = 0;
    //TODO: should have tick function?

    //For debug and user feeling
    virtual void RHISuspendRendering() {}
    virtual void RHIResumeRendering() {}
    virtual bool RHIIsRenderingSuspended() { return false; }

    virtual void RHIGetSupportResolution() = 0;

    virtual void RHIExecuteCommandList() = 0;

    virtual ArrakisComputeContext* RHIGetDefaultComputeContext() {
        ArrakisComputeContext* vComputeContext = RHIGetDefaultContext();
        return vComputeContext;
    }
    virtual ArrakisRenderContext* RHIGetDefaultContext() = 0;

    //optimization not needed here, since framegraph does it
};

//Context based API....
extern ARRAKISRHI_EXPORT ArrakisDynamicRHI* gDynamicRHI;

inline class ArrakisRenderContext* GetRenderContext() {
    return gDynamicRHI->RHIGetDefaultContext();
}

inline ArrakisWindow* RHICreateWindow(uint32_t aWidth, uint32_t aHeight, const char* aTitle,
                                      void* aWindow) {
    return gDynamicRHI->RHICreateWindow(aWidth, aHeight, aTitle, aWindow);
}

inline ArrakisRHIContext* RHISetContext(ArrakisWindow* aWindow) {
    return gDynamicRHI->RHISetContext(aWindow);
}

inline ArrakisComputeContext* RHIGetDefaultComputeContext() {
    return gDynamicRHI->RHIGetDefaultComputeContext();
}

inline void RHIAcquireBackbuffer() {
    //gDynamicRHI->RHIGetDefaultContext()->AcquireBackbuffer();
}

inline void RHIEndFrame() {
    auto vContext = gDynamicRHI->RHIGetDefaultContext();
    vContext->RHIEndFrame();
}

inline void DefragmentTexturePool() {
    //TODO
}

inline void IsTextureDataInPool() {
    //TODO
}

//Platform utilizing DynamicRHI must implement this function!
extern ARRAKISRHI_EXPORT ArrakisDynamicRHI* PlatformCreateDynamicRHI();
