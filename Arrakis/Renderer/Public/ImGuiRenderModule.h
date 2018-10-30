#pragma once

#include <vector>

class FrameGraph;
class FrameGraphBlackBoard;

class FrameGraphResource;
class FrameGraphMutableResource;

class RenderContext;
class RenderPassResource;

class ShaderTransformed;

namespace ImGuiRenderModule
{
struct ImGuiRenderData;

void RenderGui(FrameGraph& aFrameGraph, FrameGraphBlackBoard& aBlackBoard);

//Support manual setup also, without shader generated resources
FrameGraphResource* AddRenderGuiPass(FrameGraph& aFrameGraph,
                                            ImGuiRenderData& aRenderData);
FrameGraphResource* AddRenderGuiPass(FrameGraph& aFrameGraph,
                                            const std::vector<ShaderTransformed*>& aShaders);

void DrawGui(const RenderContext* aRenderContext,
             const RenderPassResource& aRenderPassResource);
};  // namespace ImGuiRenderModule