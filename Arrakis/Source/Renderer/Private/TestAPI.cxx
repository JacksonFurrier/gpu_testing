#include "ArrakisRenderer.h"
#include "ArrakisFrameGraph.h"

//#include "RHI/Public/ArrakisDynamicRHI.h" //ANTIPATTERN - NOW ONLY PROTO
//#include "RHI/Public/ArrakisShaderTransformed.h" //ANTIPATTERN - NOW ONLY PROTO

//#include "PhotontracerComp.h"

//#include "ArrakisPhotonTracerModule.h"

#include <vector>

static ArrakisFrameGraph gFrameGraph;

void SetupPhotonTracer()
{
    //setup shaders 
    //std::vector<ArrakisShaderTransformed*>  vShaders{ new PhotontracerComp() };
    //ArrakisPhotonTracerModule::AddPhotonTracerPass(gFrameGraph, vShaders);

}

void StartRenderJobs()
{
    SetupPhotonTracer();

    //RenderThread Here!
    {

    }
}