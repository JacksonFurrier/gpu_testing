#include "ArrakisRenderer.h"
#include "ArrakisFrameGraph.h"
#include "ArrakisFrameGraphBuilder.h"
#include "ArrakisFrameGraphExecutor.h"

//#include "RHI/Public/ArrakisDynamicRHI.h" //ANTIPATTERN - NOW ONLY PROTO
#include "ArrakisShaderTransformed.h" //ANTIPATTERN - NOW ONLY PROTO

#include "PhotontracerComp.h"

#include "ArrakisPhotonTracerModule.h"
#include "ArrakisModuleResource.h"

#include <vector>

static ArrakisFrameGraph gFrameGraph;

void SetupPhotonTracer()
{
    //setup shaders 
    auto vPhotonTracer = new PhotontracerComp();

    vPhotonTracer->getVertices()->Create(128);
    vPhotonTracer->getVolume()->Create(128);
    vPhotonTracer->getRandom()->Create(128);
    vPhotonTracer->getTraced()->Create(128);
    vPhotonTracer->getPhotons()->Create(128);

    std::vector<ArrakisShaderTransformed*>  vShaders{ vPhotonTracer };
    ArrakisPhotonTracerModule::AddPhotonTracerPass(gFrameGraph, vShaders);

    gFrameGraph.Build();
    //ArrakisFrameGraphBuilder vBuilder;
    //vBuilder.Build(gFrameGraph);
}

void StartRenderJobs()
{
    SetupPhotonTracer();
    ArrakisFrameGraphExecutor vExecutor;

    //RenderThread Here!
    {
        vExecutor.Execute(gFrameGraph);
    }
    //system("PAUSE");
}