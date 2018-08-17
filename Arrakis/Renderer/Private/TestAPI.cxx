#include "Renderer/Public/ArrakisFrameGraph.h"
#include "Renderer/Public/ArrakisFrameGraphBuilder.h"
#include "Renderer/Public/ArrakisFrameGraphExecutor.h"
#include "Renderer/Public/ArrakisRenderer.h"

//#include "RHI/Public/ArrakisDynamicRHI.h" //ANTIPATTERN - NOW ONLY PROTO
#include "RHI/Public/ArrakisShaderTransformed.h"  //ANTIPATTERN - NOW ONLY PROTO

#include "Shaders/TmpGenerated/PhotontracerComp.h"

#include "Renderer/Public/ArrakisModuleResource.h"
#include "Renderer/Public/ArrakisPhotonTracerModule.h"
#include "Renderer/Public/ArrakisRenderPassResource.h"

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