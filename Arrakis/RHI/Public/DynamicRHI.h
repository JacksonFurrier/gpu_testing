#pragma once

#include <vector>

#include "RHI/export.h"

#include "Core/Public/Classes/Event.h"
#include "Core/Public/UniquePtr.h"
#include "RHI/Public/Buffer.h"
#include "RHI/Public/Pipeline.h"
#include "RHI/Public/ShaderTransformed.h"

// #include "DescriptorWrite.h"
#include "DescriptorPool.h"
#include "DescriptorSetLayout.h"
// #include "ShaderStageInfo.h"

//Interface
class ARRAKIS_RHI_NO_EXPORT ComputeContext
{
  public:
    virtual ~ComputeContext() = default;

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
    virtual void RHIPushEvent(Event& aEvent) = 0;
    virtual void RHIPopEvent() = 0;
    virtual void RHISubmitCommandsHint() = 0;  //submission of command buffer to the GPU
};

class Window;
class QueueManager;
class CommandQueue;
class Buffer;
class CommandBuffer;

//Interface
class RenderContext : public ComputeContext
{
  public:
    virtual ~RenderContext() = default;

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
    virtual void RHIDrawTriangleList(uint32_t aTriangleCount, Buffer* aBuffer) = 0;
    virtual void RHISetSurface(Window* aWindow) = 0;
    virtual void RHISetPipeline(Pipeline* aPipeliner) = 0;

    virtual CommandQueue* RHIGetGlobalComputeQueue() const = 0;
    virtual CommandBuffer* RHIGetFrameCommandBuffer() const = 0;

    //Replace this with event based communication
    virtual void RHIResizeAllTransientBuffers(CommandBuffer* aCommandBuffer,
                                              uint32_t aSize) = 0;

    //and further more useless functionality...
};

class Window;
// class ShaderStageInfo;
class Pipeline;
class RHIContext;
class DescriptorPool;
class DescriptorSet;
class DescriptorSetLayout;
class DescriptorWrite;
class PipelineLayout;
class ShaderTransformed;

//Huge interface
class ARRAKIS_RHI_EXPORT DynamicRHI
{
  public:
    virtual ~DynamicRHI() {}

    virtual void RHIInit(Window* aWindow) = 0;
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

    virtual void RHICreateBuffer(const Buffer& aBuffer, uint64_t aSize = 0) = 0;

    virtual DescriptorSet* RHICreateDescriptorSet(const DescriptorPool* aPool,
                                                         const DescriptorSetLayout* aLayout,
                                                         const uint32_t aCount) = 0;
    virtual UniquePtr<DescriptorSetLayout> RHICreateDescriptorSetLayout(
      const uint32_t aDescriptorCount, const std::vector<BufferType> aTypes,
      const ShaderStage aStage) = 0;
    virtual UniquePtr<DescriptorPool> RHICreateDescriptorPool(const uint32_t aSize) = 0;
    virtual UniquePtr<DescriptorWrite> RHICreateDescriptorWrite() = 0;

    virtual UniquePtr<Buffer> RHICreateBuffer(const BufferType& aType,
                                                     const uint32_t& aDescriptorIndex,
                                                     const uint32_t& aBindingIndex,
                                                     BufferBlock* aBlock,
                                                     uint64_t aSize = 0) = 0;

    virtual UniquePtr<Buffer> RHICreateUniformBuffer(const BufferType& aType,
                                                            const uint32_t& aLocation,
                                                            BufferBlock* aBlock,
                                                            uint64_t aSize = 0) = 0;

    virtual UniquePtr<CommandBuffer> RHICreateCommandBuffer(CommandQueue* aQueue) = 0;

    virtual UniquePtr<PipelineLayout> RHICreatePipelineLayout(
      DescriptorSetLayout* aLayout) = 0;
    virtual UniquePtr<PipelineLayout> RHICreatePipelineLayout(
      const std::vector<UniquePtr<DescriptorSetLayout>>& aLayouts) = 0;

    virtual UniquePtr<ShaderStageInfo> RHICreateShaderStage(
      const ShaderTransformed* aShader) = 0;
    virtual UniquePtr<ShaderStageInfo> RHICreateShaderStage(const char* aSrcPath) = 0;
    virtual UniquePtr<ShaderStageInfo> RHICreateShaderStage(
      std::vector<uint32_t>& aSPIRSource) = 0;  //later-on

    virtual QueueManager* RHIRetriveQueueManager() = 0;

    virtual UniquePtr<Pipeline> RHICreatePipeline(
      RHIContext* aContext, Pipeline::PipelineType aType,
      PipelineLayout* aLayout, std::vector<UniquePtr<ShaderStageInfo>>&& aInfo) = 0;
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

    virtual UniquePtr<Window> RHICreateWindow(uint32_t aWidth, uint32_t aHeight,
                                                     const char* aTitle, void* aWindow) = 0;
    virtual void RHIResizeViewport() = 0;  //add functionality for pixel format
    virtual UniquePtr<RHIContext> RHISetContext(Window* aWindow) = 0;
    //TODO: should have tick function?

    //For debug and user feeling
    virtual void RHISuspendRendering() {}
    virtual void RHIResumeRendering() {}
    virtual bool RHIIsRenderingSuspended() { return false; }

    virtual void RHIGetSupportResolution() = 0;

    virtual void RHIExecuteCommandList() = 0;

    virtual UniquePtr<ComputeContext> RHIGetDefaultComputeContext() {
        auto vRenderContext = RHIGetDefaultContext();
        ComputeContext* ptr = static_cast<ComputeContext*>(vRenderContext.release());
        UniquePtr<ComputeContext> vComputeContext{ptr};
        return vComputeContext;
    }
    virtual UniquePtr<RenderContext> RHIGetDefaultContext() = 0;

    //optimization not needed here, since framegraph does it
};
