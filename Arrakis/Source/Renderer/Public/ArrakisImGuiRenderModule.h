#pragma once

#include <vector>

class ArrakisFrameGraph;
class ArrakisFrameGraphBlackBoard;

class ArrakisFrameGraphResource;
class ArrakisFrameGraphMutableResource;

class ArrakisRenderContext;
class ArrakisRenderPassResource;

class ArrakisShaderTransformed;

namespace ArrakisImGuiRenderModule
{
struct ArrakisImGuiRenderData;

void RenderGui(ArrakisFrameGraph& aFrameGraph, ArrakisFrameGraphBlackBoard& aBlackBoard);

//Support manual setup also, without shader generated resources
ArrakisFrameGraphResource* AddRenderGuiPass(ArrakisFrameGraph& aFrameGraph,
                                            ArrakisImGuiRenderData& aRenderData);
ArrakisFrameGraphResource* AddRenderGuiPass(ArrakisFrameGraph& aFrameGraph,
                                            const std::vector<ArrakisShaderTransformed*>& aShaders);

void DrawGui(const ArrakisRenderContext* aRenderContext,
             const ArrakisRenderPassResource& aRenderPassResource);
};  // namespace ArrakisImGuiRenderModule