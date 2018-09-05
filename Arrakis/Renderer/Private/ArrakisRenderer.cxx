#include "Renderer/Public/ArrakisRenderer.h"

#include "Core/Public/AML/Geometry.hpp"  // For testing
#include "Core/Public/Scene/ArrakisScene.h"
#include "Core/Public/Timer.h"
#include "RHI/Public/ArrakisDynamicRHI.h"
#include "RHI/Public/ArrakisQueueManager.h"
#include "RHI/Public/ArrakisRHIContext.h"
#include "Renderer/Public/ArrakisFrameGraph.h"
#include "Renderer/Public/ArrakisFrameGraphBuilder.h"
#include "Renderer/Public/ArrakisMeshManager.h"
#include "Renderer/Public/ArrakisRenderModule.h"
#include "Renderer/Public/ArrakisRenderPassResource.h"
#include "Shaders/TmpGenerated/TestFrag.h"
#include "Shaders/TmpGenerated/TestVert.h"

ArrakisRenderer::ArrakisRenderer(ArrakisDynamicRHI* rhi, ArrakisRHIContext* rhiContext)
  : mRhi(rhi), mRhiContext(rhiContext), mMeshManager(rhi), mQuit(false), mRenderThread() {
}

void ArrakisRenderer::SetupUp() {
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
    auto vTestVert = new TestVert(mRhi);

    vTestVert->getObjectData()->CreateForType<ArrakisModelData>(1);
    AML::mat4 mat4;
    mat4 = AML::Translate(AML::vec3(0, 0, 10));
    ArrakisModelData d;
    d.mat = AML::ConvertToGl(mat4);
    vTestVert->getObjectData()->UploadType<ArrakisModelData>(&d, 1);

    vTestVert->getSceneData()->CreateForType<ArrakisSceneData>(1);
    AML::mat4 mView = AML::Perspective(1920.f / 1080, 60.f * 3.14159265f / 180, 0.1f, 100.f)
                      * AML::LookAt(AML::vec3(2, -2, 8), AML::vec3(0, 0, 10), AML::vec3(0, 1, 0),
                                    AML::vec3(0, 0, 1));
    //mat4 = AML::rotate(3.14159265f / 2, AML::vec3(0, 0, 1));

    ArrakisSceneData sd;
    sd.mViewTransform = AML::ConvertToGl(mView);
    vTestVert->getSceneData()->UploadType<ArrakisSceneData>(&sd, 1);

    //gMeshManager.EnsureUploaded();

    std::vector<ArrakisShaderTransformed*> vRenderShaders{vTestVert, vTestFrag};
    auto vRenderData = vBuilder.Build(mRhi, mRhiContext, vRenderShaders);
    ArrakisRenderModule::AddRenderPass(mFrameGraph, vRenderData);

    ArrakisFrameGraphBuildData vData;
    vData.mContext = mRhiContext;
    vData.mMeshManager = &mMeshManager;
    mFrameGraph.Build(vData);
}

void ArrakisRenderer::StartJobs() {
    mMeshManager.Load("-");
    mMeshManager.Load("-");

    std::shared_ptr<TimeStat> vTimeStat =
      std::make_shared<TimeStat>("build/rendering.csv", "build/rendering_persistent.csv");

    mQueue =
      mRhi->RHIRetriveQueueManager()->GetCommandQueue(ArrakisQueueManager::COMPUTE_BIT, false);

    SetupUp();

    mRenderThread = std::thread([this]() {
        ArrakisFrameGraphExecuteData vData;
        vData.mContext = mRhiContext;
        vData.mMeshManager = &mMeshManager;
        while (!mQuit) {
            Timer t(TimerData("render frame", "Renderer", {}));
            ArrakisRenderPassResource vResource;
            mFrameGraph.Execute(vData);
        }
    });
}

void ArrakisRenderer::QuitJobs() {
    mQuit = true;
    if (mRenderThread.joinable())
        mRenderThread.join();
}