#include "ArrakisFrameGraph.h"
#include "ArrakisFrameGraphBuilder.h"
#include "ArrakisFrameGraphExecutor.h"
#include "ArrakisRenderer.h"

//#include "RHI/Public/ArrakisDynamicRHI.h" //ANTIPATTERN - NOW ONLY PROTO
#include "ArrakisShaderTransformed.h"  //ANTIPATTERN - NOW ONLY PROTO

#include "PhotontracerComp.h"

#include "TestFrag.h"
#include "TestVert.h"

#include "ArrakisCommandQueue.h"
#include "ArrakisModuleResource.h"
#include "ArrakisPhotonTracerModule.h"
#include "ArrakisQueueManager.h"
#include "ArrakisRHIContext.h"
#include "ArrakisRenderModule.h"
#include "ArrakisRenderPassResource.h"

#include <iostream>
#include <thread>
#include <vector>

static ArrakisFrameGraph gFrameGraph;
static ArrakisCommandQueue* gQueue;
static bool gQuit;

void SetupUp(ArrakisRHIContext* aContext) {
    ArrakisFrameGraphBuilder vBuilder;
    //setup shaders
    /*auto vPhotonTracer = new PhotontracerComp();

    vPhotonTracer->getVertices()->Create(128);
    vPhotonTracer->getVolume()->Create(128);
    vPhotonTracer->getRandom()->Create(128);
    vPhotonTracer->getTraced()->Create(128);
    vPhotonTracer->getPhotons()->Create(128);

    std::vector<ArrakisShaderTransformed*> vShaders{vPhotonTracer};
    ArrakisPhotonTracerModule::AddPhotonTracerPass(gFrameGraph, vShaders);*/

    auto vTestFrag = new TestFrag;
    auto vTestVert = new TestVert;

    std::vector<ArrakisShaderTransformed*> vRenderShaders{vTestVert, vTestFrag};
    auto vRenderData = vBuilder.Build(aContext, vRenderShaders);
    //aContext->getRendererContext()->RHISetPipeline(vRenderData->mPipeline);
    ArrakisRenderModule::AddRenderPass(gFrameGraph, vRenderData);

    gFrameGraph.Build(aContext, nullptr);
}

void RenderTask(ArrakisRHIContext* aContext, bool& aQuit) {
    while (!aQuit) {
        std::cout << "render thread running..." << std::endl;
        ArrakisRenderPassResource vResource;
        gFrameGraph.Execute(vResource, aContext, gQueue);
    }
}

void StartRenderJobs(ArrakisRHIContext* aContext) {
    gQueue = gDynamicRHI->RHIRetriveQueueManager()->GetCommandQueue(
      ArrakisQueueManager::COMPUTE_BIT, false);
    SetupUp(aContext);
    //RenderThread Here!
    gQuit = false;
    std::thread vRenderThread(RenderTask, aContext, std::ref(gQuit));
    vRenderThread.detach();
    //system("PAUSE");
}