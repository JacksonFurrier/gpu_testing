#include "ArrakisFrameGraph.h"

#include "RHI/Public/ArrakisDynamicRHI.h" //ANTIPATTERN - NOW ONLY PROTO
#include "RHI/Public/ArrakisShaderTransformed.h" //ANTIPATTERN - NOW ONLY PROTO

#include "LightmapbuilderComp.h"
#include "PhotonemissionComp.h"
#include "PhotontracerComp.h"

#include "ArrakisPhotonTracerModule.h"

#include <vector>

void TestPhotonTracer()
{
    ArrakisFrameGraph vFrameGraph;

    auto vLightMapBuilder = new LightmapbuilderComp();
    auto vPhotonEmission = new PhotonemissionComp();
    auto vPhotonTracerCom = new PhotontracerComp();

    //size must be set up before building entire framegraph!
    
    
    //define dependencies
    

    //compile or defer-compile entire framegraph or framegraphs!
}
