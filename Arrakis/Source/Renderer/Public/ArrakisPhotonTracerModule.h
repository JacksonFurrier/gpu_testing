#pragma once

#include <vector>

class ArrakisFrameGraph;
class ArrakisFrameGraphBlackBoard;

class ArrakisFrameGraphResource;
class ArrakisFrameGraphMutableResource;

class ArrakisRenderContext;
class ArrakisRenderPassResource;

class ArrakisShaderTransformed;

namespace ArrakisPhotonTracerModule
{
    struct ArrakisPhotonTracerData;
        
    ArrakisFrameGraphResource* AddPhotonTracerPass(ArrakisFrameGraph& aFrameGraph, const std::vector<ArrakisShaderTransformed*>& aShaders);

    void DispatchPhotonTracer(const ArrakisRenderContext* aRenderContext, const ArrakisRenderPassResource& aRenderPassResource);
};