#include "ArrakisFrameGraph.h"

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

    //define interdependencies
    //TODO
    //define dependencies
    
}
