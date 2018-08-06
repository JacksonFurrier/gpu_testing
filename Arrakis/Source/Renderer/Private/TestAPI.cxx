#include "ArrakisRenderer.h"
#include "ArrakisFrameGraph.h"
#include "ArrakisModule.h"

//#include "RHI/Public/ArrakisDynamicRHI.h" //ANTIPATTERN - NOW ONLY PROTO
#include "ArrakisShaderTransformed.h" //ANTIPATTERN - NOW ONLY PROTO

#include "PhotontracerComp.h"

#include "ArrakisPhotonTracerModule.h"

#include <vector>

static ArrakisFrameGraph gFrameGraph;

void SetupPhotonTracer()
{
    //setup shaders 
    std::vector<ArrakisShaderTransformed*>  vShaders{ new PhotontracerComp() };
    auto m = ArrakisPhotonTracerModule::AddPhotonTracerPass(gFrameGraph, vShaders);

}

void StartRenderJobs()
{
    SetupPhotonTracer();

    //RenderThread Here!
    {

    }
    //system("PAUSE");
}