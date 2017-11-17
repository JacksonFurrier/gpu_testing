#include "ArrakisFrameGraph.h"

#include <unordered_map>
#include <memory>

static std::unordered_map<std::string, std::shared_ptr<ArrakisFrameGraphTMP::ArrakisCallback> > gArrakisFramegraphCallbacks;


ArrakisFrameGraph::ArrakisFrameGraph()
{
    
}

void ArrakisFrameGraph::AddRenderModuleCallbacks(std::string aCallbackName, ArrakisFrameGraphTMP::ArrakisCallback&& aCallbacks)                                            
{
    gArrakisFramegraphCallbacks.emplace(aCallbackName, std::make_shared<ArrakisFrameGraphTMP::ArrakisCallback>(aCallbacks));
}
