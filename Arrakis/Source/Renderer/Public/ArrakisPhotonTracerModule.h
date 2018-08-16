#pragma once

#include <vector>

class ArrakisFrameGraph;
class ArrakisFrameGraphBlackBoard;

class ArrakisFrameGraphResource;
class ArrakisFrameGraphMutableResource;

class ArrakisRenderContext;
class ArrakisRenderPassResource;

class ArrakisShaderTransformed;

class ArrakisModuleResources;

namespace ArrakisPhotonTracerModule
{
struct ArrakisPhotonTracerData;

void AddPhotonTracerPass(ArrakisFrameGraph& aFrameGraph,
                         const std::vector<ArrakisShaderTransformed*>& aShaders);

void DispatchPhotonTracer(const ArrakisRenderContext* aRenderContext,
                          const ArrakisRenderPassResource& aRenderPassResource);
};  // namespace ArrakisPhotonTracerModule