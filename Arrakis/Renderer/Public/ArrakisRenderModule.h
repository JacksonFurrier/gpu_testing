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

#include "ArrakisFrameGraphBuilder.h"

namespace ArrakisRenderModule
{
struct ArrakisRenderData;

void AddRenderPass(ArrakisFrameGraph& aFrameGraph,
                   ArrakisFrameGraphBuilder::ModuleData* vModuleData);
};  // namespace ArrakisRenderModule