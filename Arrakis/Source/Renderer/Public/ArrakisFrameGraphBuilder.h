#pragma once
#include <memory>
#include <vector>

class ArrakisFrameGraph;
class ArrakisFrameGraphResource;
class ArrakisFrameGraphMutableResource;
class ArrakisShaderTransformed;
class ArrakisFrameGraphBuilderImpl;
class ArrakisRenderContext;
class ArrakisRHIContext;
class ArrakisCommandBuffer;
class ArrakisCommandQueue;

class ArrakisFrameGraphBuilder
{
  public:
    using tPtr = std::shared_ptr<ArrakisFrameGraphBuilderImpl>;
    using tConstPtr = std::shared_ptr<const ArrakisFrameGraphBuilderImpl>;

    struct ModuleData
    {
        ArrakisCommandBuffer* mCommandBuffer;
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

    ModuleData CreateResources(ArrakisCommandQueue* aQueue,
                               const std::vector<ArrakisShaderTransformed*>& aShaders) const;

    //interface to create resources for non-automatic creation
    void CreateTexture();
    void CreateBuffer();
    void CreateSampler();

    //compile ArrakisFrameGraph
    void Build(const ArrakisFrameGraph& aFrameGraph);  //shall we propagate?

  private:
    tPtr mImpl;
};