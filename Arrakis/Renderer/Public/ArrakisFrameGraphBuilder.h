#pragma once

#include <memory>
#include <vector>

#include "ArrakisModuleResource.h"

class ArrakisFrameGraph;
class ArrakisFrameGraphResource;
class ArrakisFrameGraphMutableResource;
class ArrakisShaderTransformed;
class ArrakisFrameGraphBuilderImpl;
class ArrakisRenderContext;
class ArrakisDynamicRHI;
class ArrakisRHIContext;
class ArrakisCommandBuffer;
class ArrakisCommandQueue;
class ArrakisPipelineLayout;
class ArrakisPipeline;
class ArrakisDescriptorPool;
class ArrakisDescriptorSetLayout;
class ArrakisDescriptorSet;
class ArrakisDescriptorWrite;

class ArrakisFrameGraphBuilder
{
  public:
    using tPtr = std::shared_ptr<ArrakisFrameGraphBuilderImpl>;
    using tConstPtr = std::shared_ptr<const ArrakisFrameGraphBuilderImpl>;

    struct ModuleData
    {
        ArrakisCommandBuffer* mCommandBuffer;
        ArrakisPipelineLayout* mPipelineLayout;
        ArrakisPipeline* mPipeline;
        ArrakisDescriptorPool* mDescriptorPool;
        //union
        //{
        //    ArrakisDescriptorSetLayout* mDescriptorSetLayout;
        std::vector<ArrakisDescriptorSetLayout*> mDescriptorSetLayouts;
        //};
        //union
        //{
        //    ArrakisDescriptorSet* mDescriptorSet;
        std::vector<ArrakisDescriptorSet*> mDescriptorSets;
        //};
        ArrakisDescriptorWrite* mDescriptorWrite;
        ArrakisModuleResources mResources;
    };

    ArrakisFrameGraphBuilder();
    ArrakisFrameGraphBuilder& operator=(const ArrakisFrameGraphBuilder&) = delete;
    ArrakisFrameGraphBuilder(const ArrakisFrameGraphBuilder&) = delete;

    //support manual setup
    ArrakisFrameGraphResource* ReadInput(ArrakisFrameGraphResource* aInput);
    ArrakisFrameGraphMutableResource* UseRenderTarget(
      ArrakisFrameGraphMutableResource* aRenderTarget);

    //set dependencies in FrameGraph with the help of converted Shaders
    ArrakisFrameGraphResource* ReadInput(const std::vector<ArrakisShaderTransformed*>& aShaders);
    ArrakisFrameGraphMutableResource* UseRenderTarget(
      const std::vector<ArrakisShaderTransformed*>& aShaders);

    ModuleData* CreateResources(ArrakisDynamicRHI* aRhi, ArrakisRHIContext* aContext,
                                const std::vector<ArrakisShaderTransformed*>& aShaders) const;

    //interface to create resources for non-automatic creation
    void CreateTexture();
    void CreateBuffer();
    void CreateSampler();

    //compile ArrakisFrameGraph
    void Build(const ArrakisFrameGraph& aFrameGraph);  //shall we propagate?
    ModuleData* Build(ArrakisDynamicRHI* aRhi, ArrakisRHIContext* aContext,
                      const std::vector<ArrakisShaderTransformed*>& aShaders);

  private:
    tPtr mImpl;
};