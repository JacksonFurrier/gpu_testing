#pragma once

#include <vector>

class FrameGraph;
class FrameGraphBlackBoard;

class FrameGraphResource;
class FrameGraphMutableResource;

class RenderContext;
class RenderPassResource;

class ShaderTransformed;

class ModuleResources;
class CommandQueue;

namespace PhotonTracerModule
{
struct PhotonTracerData;

void AddPhotonTracerPass(FrameGraph& aFrameGraph,
                         const std::vector<ShaderTransformed*>& aShaders);

void DispatchPhotonTracer(CommandQueue* aQueue,
                          const RenderPassResource& aRenderPassResource);
};  // namespace PhotonTracerModule