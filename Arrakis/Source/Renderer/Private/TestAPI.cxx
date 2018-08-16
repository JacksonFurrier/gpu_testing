#include "ArrakisFrameGraph.h"
#include "ArrakisFrameGraphBuilder.h"
#include "ArrakisFrameGraphExecutor.h"
#include "ArrakisRenderer.h"

//#include "RHI/Public/ArrakisDynamicRHI.h" //ANTIPATTERN - NOW ONLY PROTO
#include "ArrakisShaderTransformed.h"  //ANTIPATTERN - NOW ONLY PROTO

#include "PhotontracerComp.h"

#include "ArrakisModuleResource.h"
#include "ArrakisPhotonTracerModule.h"
#include "ArrakisRenderPassResource.h"

#include <vector>

static ArrakisFrameGraph gFrameGraph;

void SetupUp() {
    //setup shaders
    auto vPhotonTracer = new PhotontracerComp();

    vPhotonTracer->getVertices()->Create(128);
    vPhotonTracer->getVolume()->Create(128);
    vPhotonTracer->getRandom()->Create(128);
    vPhotonTracer->getTraced()->Create(128);
    vPhotonTracer->getPhotons()->Create(128);

    std::vector<ArrakisShaderTransformed*> vShaders{vPhotonTracer};
    ArrakisPhotonTracerModule::AddPhotonTracerPass(gFrameGraph, vShaders);

    gFrameGraph.Build();
}

void StartRenderJobs() {
    SetupUp();

    //ArrakisRenderContext* vContext;
    //RenderThread Here!
    {
        //ArrakisRenderPassResource vResource;
        //gFrameGraph.Execute(vResource, vContext);
    }
    //system("PAUSE");
}