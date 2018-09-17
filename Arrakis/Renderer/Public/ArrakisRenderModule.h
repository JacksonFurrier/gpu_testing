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

namespace ArrakisRenderModule
{
struct ArrakisRenderData;

void AddRenderPass(ArrakisFrameGraph& aFrameGraph,
                   ArrakisFrameGraphBuilder::ModuleData* vModuleData, TestFrag* aTestFrag,
                   TestVert* aTestVert);
};  // namespace ArrakisRenderModule