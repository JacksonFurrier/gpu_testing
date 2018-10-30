#pragma once

#include <memory>
#include <vector>

#include "ModuleResource.h"

#include "Core/Public/SharedPtr.h"
#include "Core/Public/UniquePtr.h"

class FrameGraph;
class FrameGraphResource;
class FrameGraphMutableResource;
class ShaderTransformed;
class FrameGraphBuilderImpl;
class RenderContext;
class DynamicRHI;
class RHIContext;
class CommandBuffer;
class CommandQueue;
class PipelineLayout;
class Pipeline;
class DescriptorPool;
class DescriptorSetLayout;
class DescriptorSet;
class DescriptorWrite;

class FrameGraphBuilder
{
  public:
    using tPtr = std::shared_ptr<FrameGraphBuilderImpl>;
    using tConstPtr = std::shared_ptr<const FrameGraphBuilderImpl>;

    struct ModuleData
    {
        CommandBuffer* mCommandBuffer;
        UniquePtr<PipelineLayout> mPipelineLayout;
        UniquePtr<Pipeline> mPipeline;
        UniquePtr<DescriptorPool> mDescriptorPool;
        //union
        //{
        //    DescriptorSetLayout* mDescriptorSetLayout;
        std::vector<UniquePtr<DescriptorSetLayout>> mDescriptorSetLayouts;
        //};
        //union
        //{
        //    DescriptorSet* mDescriptorSet;
        std::vector<DescriptorSet*> mDescriptorSets;
        //};
        UniquePtr<DescriptorWrite> mDescriptorWrite;
        ModuleResources mResources;
    };

    FrameGraphBuilder();
    FrameGraphBuilder& operator=(const FrameGraphBuilder&) = delete;
    FrameGraphBuilder(const FrameGraphBuilder&) = delete;

    //support manual setup
    FrameGraphResource* ReadInput(FrameGraphResource* aInput);
    FrameGraphMutableResource* UseRenderTarget(
      FrameGraphMutableResource* aRenderTarget);

    //set dependencies in FrameGraph with the help of converted Shaders
    FrameGraphResource* ReadInput(
      const std::vector<SharedPtr<ShaderTransformed>>& aShaders);
    FrameGraphMutableResource* UseRenderTarget(
      const std::vector<SharedPtr<ShaderTransformed>>& aShaders);

    SharedPtr<ModuleData> CreateResources(
      DynamicRHI* aRhi, RHIContext* aContext,
      const std::vector<SharedPtr<ShaderTransformed>>& aShaders) const;

    //interface to create resources for non-automatic creation
    void CreateTexture();
    void CreateBuffer();
    void CreateSampler();

    //compile FrameGraph
    void Build(const FrameGraph& aFrameGraph);  //shall we propagate?
    SharedPtr<ModuleData> Build(DynamicRHI* aRhi, RHIContext* aContext,
                                const std::vector<SharedPtr<ShaderTransformed>>& aShaders);

  private:
    tPtr mImpl;
};