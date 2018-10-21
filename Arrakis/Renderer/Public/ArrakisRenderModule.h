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
class ArrakisCommandQueue;
class ArrakisBuffer;

class TestFrag;
class TestVert;

#include "ArrakisFrameGraphBuilder.h"

#include "Core/Public/SharedPtr.h"

namespace ArrakisRenderModule
{
struct ArrakisRenderData;

void AddRenderPass(ArrakisFrameGraph& aFrameGraph,
                   SharedPtr<ArrakisFrameGraphBuilder::ModuleData> vModuleData,
                   SharedPtr<TestFrag> aTestFrag, SharedPtr<TestVert> aTestVert);
};  // namespace ArrakisRenderModule