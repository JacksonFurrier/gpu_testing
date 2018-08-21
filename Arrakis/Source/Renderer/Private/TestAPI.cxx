#include "ArrakisFrameGraph.h"
#include "ArrakisFrameGraphBuilder.h"
#include "ArrakisFrameGraphExecutor.h"
#include "ArrakisRenderer.h"

//#include "RHI/Public/ArrakisDynamicRHI.h" //ANTIPATTERN - NOW ONLY PROTO
#include "ArrakisShaderTransformed.h"  //ANTIPATTERN - NOW ONLY PROTO

#include "PhotontracerComp.h"

#include "ArrakisModuleResource.h"
#include "ArrakisPhotonTracerModule.h"
//#include "ArrakisRHIContext.h"
#include "ArrakisCommandQueue.h"
#include "ArrakisQueueManager.h"
#include "ArrakisRenderPassResource.h"

#include <vector>

static ArrakisFrameGraph gFrameGraph;
static ArrakisCommandQueue* gQueue;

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

    gFrameGraph.Build(gQueue);
}

void StartRenderJobs(ArrakisRHIContext* aContext) {
    gQueue =
      gDynamicRHI->RHIRetriveQueueManager()->GetCommandQueue(ArrakisQueueManager::COMPUTE_BIT);
    SetupUp();
    //RenderThread Here!
    {
        ArrakisRenderPassResource vResource;
        //gFrameGraph.Execute(vResource, gContext);
    }
    //system("PAUSE");
}