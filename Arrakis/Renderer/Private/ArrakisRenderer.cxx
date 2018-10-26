#include "Renderer/Public/ArrakisRenderer.h"

#include "Core/Public/Scene/ArrakisScene.h"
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

#include "Core/Public/SharedPtr.h"

ArrakisRenderer::ArrakisRenderer(ArrakisDynamicRHI* rhi, ArrakisRHIContext* rhiContext,
                                 std::shared_ptr<TmpSharedData> aSharedData)
  : mRhi(rhi),
    mRhiContext(rhiContext),
    mSharedData(aSharedData),
    mMeshManager(rhi),
    mQuit(false),
    mRenderThread(),
    mTimeStat("build/rendering.csv", "build/rendering_persistent.csv") {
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

    auto vTestFrag = makeShared<TestFrag>(mRhi);
    auto vTestVert = makeShared<TestVert>(mRhi);

    vTestVert->getObjectData()->CreateForType<ArrakisModelData>(1);
    AML::mat4 mat4;
    //mat4 = AML::Translate(AML::vec3(0, 0, 10));
    ArrakisModelData d;
    d.mat = AML::ConvertToGl(mat4);
    vTestVert->getObjectData()->UploadType<ArrakisModelData>(&d, 1);

    vTestVert->getSceneData()->CreateForType<ArrakisSceneData>(1);
    // AML::vec3 campos = AML::vec3(1, 1, -1);
    // AML::mat4 mView =
    //   AML::Perspective(1920.f / 1080, 60.f * 3.14159265f / 180, 0.1f, 100.f)
    //   * AML::LookAt(campos, AML::vec3(0.5f), AML::vec3(0, 1, 0), AML::vec3(0, 0, 1));
    // //mat4 = AML::rotate(3.14159265f / 2, AML::vec3(0, 0, 1));

    // ArrakisSceneData sd;
    // sd.mViewTransform = AML::ConvertToGl(mView);
    // vTestVert->getSceneData()->UploadType<ArrakisSceneData>(&sd, 1);

    //gMeshManager.EnsureUploaded();

    vTestFrag->getVolumeInnerData()->Create(mVolumeData.GetInnerBufferSize());
    vTestFrag->getVolumeLeafData()->Create(mVolumeData.GetLeafBufferSize());
    std::vector<uint8_t> vInnerData(mVolumeData.GetInnerBufferSize());
    std::vector<uint8_t> vLeafData(mVolumeData.GetLeafBufferSize());
    mVolumeData.Write(vInnerData.data(), vLeafData.data());  //temporary solution
    vTestFrag->getVolumeInnerData()->UploadType(vInnerData);
    vTestFrag->getVolumeLeafData()->UploadType(vLeafData);

    std::vector<TestFragResources::PointLight> vPointLights{
      {AML::vec4(0.5f, 0.5f, -1, 1), AML::vec4(1, 0.95, 0.7, 0) * 4}};
    AML::uvec4 vLightConfig;
    vLightConfig.x = vPointLights.size();
    //TODO do this better
    std::vector<uint8_t> vSerializedLights(
      sizeof(vLightConfig) + vPointLights.size() * sizeof(TestFragResources::PointLight));
    *reinterpret_cast<AML::uvec4*>(vSerializedLights.data()) = vLightConfig;
    for (uint32_t i = 0; i < vPointLights.size(); ++i) {
        reinterpret_cast<TestFragResources::PointLight*>(
          vSerializedLights.data() + sizeof(vLightConfig))[i] = vPointLights[i];
    }
    vTestFrag->getLights()->Create(vSerializedLights.size());
    vTestFrag->getLights()->UploadData(vSerializedLights.data(), vSerializedLights.size());

    vTestFrag->getParamBlock()->CreateForType<TestFragResources::param_block>(1);

    //ArrakisFrameGraphBuilder::ModuleData* vEventData = new ArrakisFrameGraphBuilder::ModuleData;
    //vEventData->mResources = ArrakisModuleResources({}, {}, {});
    //It should use an other ModuleData object, but there is a bug, it cannot

    std::vector<SharedPtr<ArrakisShaderTransformed>> vRenderShaders{vTestVert, vTestFrag};
    auto vRenderData = vBuilder.Build(mRhi, mRhiContext, vRenderShaders);
    ArrakisRenderModule::AddRenderPass(mFrameGraph, vRenderData, vTestFrag, vTestVert);

    ArrakisFrameGraphBuildData vData;
    vData.mContext = mRhiContext;
    vData.mMeshManager = &mMeshManager;
    mFrameGraph.Build(vData);
}

void ArrakisRenderer::StartJobs() {
    mMeshManager.Clear();
    mMeshManager.AddVertices(mMeshManager.GenerateBoundingBox(50, AML::vec3(0.7f)));
    mMeshManager.AddVertices(
      mMeshManager.GenerateCornellBox(AML::vec3(1.05f), AML::vec3(0.5f), 0, 0, 0));
    //mMeshManager.AddVertices(mMeshManager.Load("-"));
    //mMeshManager.AddVertices(mMeshManager.Load("-"));
    // mVolumeData.LoadBunny();
    //mVolumeData.Load("D:/Models/Generated/small_series-000000");
    // mVolumeData.LoadFromFolder("D:/Models/CT Angiogram/Data/DICOM/PA0/ST0/SE1", 16);
    // mVolumeData.Map([](auto val) { return 200 * val; });

    // mVolumeData.Filter(
    //   [](float aDistsquare, ArrakisVolumeData::Density aCurrent,
    //      ArrakisVolumeData::Density aOther) -> float { return 1 / (1 + aDistsquare); },
    //   AML::uvec3(2, 2, 2));
    // mVolumeData.Save("D:/Models/Generated/pta_st0_se1_filtered");
    // mVolumeData.Load("D:/Models/Generated/pta_st0_se1_filtered");
    // mVolumeData.Rescale(AML::uvec3(64, 64, 64));
    // mVolumeData.Save("D:/Models/Generated/pta_st0_se1_filtered_small");
    // mVolumeData.Save("D:/Models/Generated/pta_st0_se1_small");

    // mVolumeData.Load("D:/Models/Generated/pta_st0_se1_small");
    mVolumeData.Load("D:/Models/Generated/pta_st0_se1_filtered_small");
    // mVolumeData.ExportDataStats("datastats.png", 512, 512);

    // mVolumeData.LoadFromFolder("D:/Models/Micro/grp2/grp2_final_tiff/coloc",
    //                            ".*grp2_final_[0-9]{3}.tif");

    ArrakisVolumeData::TransferFunction vTransfer(0.01f);
    std::cout << "Generating volume hierarchi" << std::endl;
    mVolumeData.GenerateNTree(vTransfer, 0.01);
    std::cout << "Voxels: " << mVolumeData.VoxelCount() << " / "
              << mVolumeData.GetDimensions().x * mVolumeData.GetDimensions().y
                   * mVolumeData.GetDimensions().z
              << std::endl;
    std::cout << "Volume depth: " << mVolumeData.VolumeDepth() << std::endl;
    std::cout << "Inner nodes: " << mVolumeData.InnerCount() << std::endl;
    std::cout << "Leaf nodes: " << mVolumeData.LeafCount() << std::endl;

    mQueue =
      mRhi->RHIRetriveQueueManager()->GetCommandQueue(ArrakisQueueManager::COMPUTE_BIT, false);

    SetupUp();

    mRenderThread = std::thread([this]() {
        ArrakisFrameGraphExecuteData vData;
        vData.mContext = mRhiContext;
        vData.mMeshManager = &mMeshManager;
        vData.mSharedData = mSharedData.get();
        while (!mQuit) {
            Timer t(TimerData("render frame", "Renderer", {}));
            // ArrakisRenderPassResource vResource;
            mFrameGraph.Execute(vData);
        }
    });
}

void ArrakisRenderer::QuitJobs() {
    mQuit = true;
    if (mRenderThread.joinable())
        mRenderThread.join();
}