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
class Buffer;

class TestFrag;
class TestVert;

#include "FrameGraphBuilder.h"

#include "Core/Public/SharedPtr.h"

namespace RenderModule
{
struct RenderData;

void AddRenderPass(FrameGraph& aFrameGraph,
                   SharedPtr<FrameGraphBuilder::ModuleData> vModuleData,
                   SharedPtr<TestFrag> aTestFrag, SharedPtr<TestVert> aTestVert);
};  // namespace RenderModule