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
#include "ArrakisMeshManager.h"
#include "ArrakisModuleResource.h"
#include "ArrakisPhotonTracerModule.h"
#include "ArrakisQueueManager.h"
#include "ArrakisRHIContext.h"
#include "ArrakisRenderModule.h"
#include "ArrakisRenderPassResource.h"
#include "Timer.h"

#include "AML/Geometry.hpp"  // For testing
#include "Scene/ArrakisScene.h"

#include <iostream>
#include <memory>
#include <thread>
#include <vector>

static ArrakisFrameGraph gFrameGraph;
static ArrakisCommandQueue* gQueue;
static bool gQuit;
static std::thread gRenderThread;
static ArrakisMeshManager gMeshManager;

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

    vTestVert->getObjectData()->CreateForType<ArrakisModelData>(1);
    AML::mat4 mat4;
    mat4 = AML::Translate(AML::vec3(0, 0, 0));
    ArrakisModelData d;
    d.mat = AML::ConvertToGl(mat4);
    vTestVert->getObjectData()->UploadType<ArrakisModelData>(&d, 1);

    AML::mat4 vm;
    vm[1][1] = -1;
    vm[2][2] = 1 / 2.f;
    vm[3][2] = 1 / 2.f;

    vTestVert->getSceneData()->CreateForType<ArrakisSceneData>(1);
    AML::mat4 mView = vm * AML::Perspective(1920.f / 1080, 60.f * 3.14159265f / 180, 0.1f, 100.f)
                      * AML::LookAt(AML::vec3(0, 0, -1), AML::vec3(0, 0, 2), AML::vec3(0, 1, 0),
                                    AML::vec3(0, 0, 1));
    //mat4 = AML::rotate(3.14159265f / 2, AML::vec3(0, 0, 1));

    ArrakisSceneData sd;
    auto v = vm * mView * AML::vec4(0, 0, 0, 1);
    sd.mViewTransform = AML::ConvertToGl(mView);
    vTestVert->getSceneData()->UploadType<ArrakisSceneData>(&sd, 1);

    //gMeshManager.EnsureUploaded();

    std::vector<ArrakisShaderTransformed*> vRenderShaders{vTestVert, vTestFrag};
    auto vRenderData = vBuilder.Build(aContext, vRenderShaders);
    ArrakisRenderModule::AddRenderPass(gFrameGraph, vRenderData);

    ArrakisFrameGraphBuildData vData;
    vData.mContext = aContext;
    vData.mMeshManager = &gMeshManager;
    gFrameGraph.Build(vData);
}

void RenderTask(ArrakisRHIContext* aContext, bool& aQuit, std::shared_ptr<TimeStat> aTimeStat) {
    ArrakisFrameGraphExecuteData vData;
    vData.mContext = aContext;
    vData.mMeshManager = &gMeshManager;
    while (!aQuit) {
        Timer t(TimerData("render frame", "Renderer", {}));
        ArrakisRenderPassResource vResource;
        gFrameGraph.Execute(vData);
    }
}

void StartRenderJobs(ArrakisRHIContext* aContext) {
    gMeshManager.Load("-");
    gMeshManager.Load("-");

    std::shared_ptr<TimeStat> vTimeStat =
      std::make_shared<TimeStat>("build/rendering.csv", "build/rendering_persistent.csv");
    gQueue = gDynamicRHI->RHIRetriveQueueManager()->GetCommandQueue(
      ArrakisQueueManager::COMPUTE_BIT, false);
    SetupUp(aContext);
    //RenderThread Here!
    gQuit = false;
    gRenderThread = std::thread(RenderTask, aContext, std::ref(gQuit), vTimeStat);
    //gRenderThread.detach();
    //system("PAUSE");
}

void QuitRenderJobs() {
    gQuit = true;
    if (gRenderThread.joinable())
        gRenderThread.join();
}