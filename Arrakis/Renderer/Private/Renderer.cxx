#include "Renderer/Public/Renderer.h"

#include "Core/Public/Scene/Scene.h"
#include "RHI/Public/DynamicRHI.h"
#include "RHI/Public/QueueManager.h"
#include "RHI/Public/RHIContext.h"
#include "Renderer/Public/FrameGraph.h"
#include "Renderer/Public/FrameGraphBuilder.h"
#include "Renderer/Public/MeshManager.h"
#include "Renderer/Public/RenderModule.h"
#include "Renderer/Public/RenderPassResource.h"
#include "Shaders/TmpGenerated/TestFrag.h"
#include "Shaders/TmpGenerated/TestVert.h"

#include "Core/Public/SharedPtr.h"

Renderer::Renderer(DynamicRHI* rhi, RHIContext* rhiContext,
                   std::shared_ptr<TmpSharedData> aSharedData)
  : mRhi(rhi),
    mRhiContext(rhiContext),
    mSharedData(aSharedData),
    mMeshManager(rhi),
    mQuit(false),
    mRenderThread(),
    mTimeStat("build/rendering.csv", "build/rendering_persistent.csv") {
}

void Renderer::SetupUp() {
    FrameGraphBuilder vBuilder;

    //setup shaders
    /*auto vPhotonTracer = new PhotontracerComp();

    vPhotonTracer->getVertices()->Create(128);
    vPhotonTracer->getVolume()->Create(128);
    vPhotonTracer->getRandom()->Create(128);
    vPhotonTracer->getTraced()->Create(128);
    vPhotonTracer->getPhotons()->Create(128);

    std::vector<ShaderTransformed*> vShaders{vPhotonTracer};
    PhotonTracerModule::AddPhotonTracerPass(gFrameGraph, vShaders);*/

    auto vTestFrag = makeShared<TestFrag>(mRhi);
    auto vTestVert = makeShared<TestVert>(mRhi);

    vTestVert->getObjectData()->CreateForType<ModelData>(1);
    AML::mat4 mat4;
    //mat4 = AML::Translate(AML::vec3(0, 0, 10));
    ModelData d;
    d.mat = AML::ConvertToGl(mat4);
    vTestVert->getObjectData()->UploadType<ModelData>(&d, 1);

    vTestVert->getSceneData()->CreateForType<SceneData>(1);
    // AML::vec3 campos = AML::vec3(1, 1, -1);
    // AML::mat4 mView =
    //   AML::Perspective(1920.f / 1080, 60.f * 3.14159265f / 180, 0.1f, 100.f)
    //   * AML::LookAt(campos, AML::vec3(0.5f), AML::vec3(0, 1, 0), AML::vec3(0, 0, 1));
    // //mat4 = AML::rotate(3.14159265f / 2, AML::vec3(0, 0, 1));

    // SceneData sd;
    // sd.mViewTransform = AML::ConvertToGl(mView);
    // vTestVert->getSceneData()->UploadType<SceneData>(&sd, 1);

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

    //FrameGraphBuilder::ModuleData* vEventData = new FrameGraphBuilder::ModuleData;
    //vEventData->mResources = ModuleResources({}, {}, {});
    //It should use an other ModuleData object, but there is a bug, it cannot

    std::vector<SharedPtr<ShaderTransformed>> vRenderShaders{vTestVert, vTestFrag};
    auto vRenderData = vBuilder.Build(mRhi, mRhiContext, vRenderShaders);
    RenderModule::AddRenderPass(mFrameGraph, vRenderData, vTestFrag, vTestVert);

    FrameGraphBuildData vData;
    vData.mContext = mRhiContext;
    vData.mMeshManager = &mMeshManager;
    mFrameGraph.Build(vData);
}

void Renderer::StartJobs() {
    mMeshManager.Clear();
    mMeshManager.AddVertices(mMeshManager.GenerateBoundingBox(50, AML::vec3(0.7f)));
    mMeshManager.AddVertices(
      mMeshManager.GenerateCornellBox(AML::vec3(1.05f), AML::vec3(0.5f), 0, 0, 0));
    //mMeshManager.AddVertices(mMeshManager.Load("-"));
    //mMeshManager.AddVertices(mMeshManager.Load("-"));
    // mVolumeData.LoadBunny();
    //mVolumeData.Load("D:/Models/Generated/small_series-000000");
    // mVolumeData.LoadFromFolder("D:/Models/CT Angiogram/Data/DICOM/PA0/ST0/SE1", ".*IM[0-9]{1,3}",
    //                            16);
    // mVolumeData.Map([](auto val) { return 200 * val; });

    // mVolumeData.Filter(
    //   [](float aDistsquare, VolumeData::Density aCurrent,
    //      VolumeData::Density aOther) -> float { return 1 / (1 + aDistsquare); },
    //   AML::uvec3(2, 2, 2));
    // mVolumeData.Save("D:/Models/Generated/pta_st0_se1");
    // mVolumeData.Save("D:/Models/Generated/pta_st0_se1_filtered");
    // mVolumeData.Load("D:/Models/Generated/pta_st0_se1_filtered");
    // mVolumeData.Rescale(AML::uvec3(64, 64, 64));
    // mVolumeData.Save("D:/Models/Generated/pta_st0_se1_filtered_small");
    // mVolumeData.Save("D:/Models/Generated/pta_st0_se1_small");

    // mVolumeData.Load("D:/Models/Generated/pta_st0_se1_small");
    // mVolumeData.Load("D:/Models/Generated/pta_st0_se1_filtered_small");
    // mVolumeData.ExportDataStats("datastats.png", 512, 512);

    // mVolumeData.LoadFromFolder("D:/Models/Micro/grp2/grp2_final_tiff/coloc",
    //                            ".*grp2_final_[0-9]{3}.tif");

    // mVolumeData.LoadFromFolder("D:/Models/Micro/grp2/grp2_final_tiff/grn",
    //                            ".*grp2_final_C0_[0-9]{3}.tif");
    // mVolumeData.setVoxelSize(AML::vec3(0.014, 0.06, 0.014));

    // mVolumeData.LoadFromFolder("D:/Models/Micro", ".*30552.tif");
    mVolumeData.Import("D:/Models/Micro/30552.tif");
    // mVolumeData.Import("D:/Models/Micro/30568.tif");
    // mVolumeData.Import("D:/Models/Micro/35161.tif");
    // mVolumeData.Import("D:/Models/Micro/30567.tif");
    // mVolumeData.Import("D:/Models/Micro/13607.tif");
    // mVolumeData.Import("D:/Models/Micro/13383.tif");
    // mVolumeData.Import("D:/Models/Micro/samples/tubhiswt-2D/tubhiswt_C0.ome.tif");
    // mVolumeData.TransformBlackToTransparent();
    // mVolumeData.Import("D:/Models/Micro/102003ARGBcombined.tiff");
    // mVolumeData.Import("D:/Models/Micro/grp2/grp2_final_tiff/coloc/grp2_final_032.tif");
    // mVolumeData.Import("D:/Models/Micro/14_242A_SOX9_1_Wholeslide_Default_Extended.tif");
    // mVolumeData.Import("D:/Models/Micro/FLIM-ModuloAlongC.ome.tiff");
    // mVolumeData.Import("D:/Models/Micro/BT19BR2_GFAP-1_N.tif");
    const auto vDim = mVolumeData.GetDimensions();
    mVolumeData.setVoxelSize(AML::vec3(1, 1, 10));

    // AML::uvec3 vSize(8, 8, 8);
    // // mVolumeData.SetDimensions(AML::uvec3(4, 4, 3));
    // mVolumeData.SetDimensions(vSize);
    // mVolumeData.SetVoxel(500, AML::uvec3(3, 3, 3));
    // mVolumeData.SetVoxel(500, AML::uvec3(0, 0, 0));
    // mVolumeData.SetVoxel(500, AML::uvec3(0, 0, vSize.z - 1));
    // mVolumeData.SetVoxel(500, AML::uvec3(0, vSize.y - 1, 0));
    // mVolumeData.SetVoxel(500, AML::uvec3(0, vSize.y - 1, vSize.z - 1));
    // mVolumeData.SetVoxel(500, AML::uvec3(vSize.x - 1, 0, 0));
    // mVolumeData.SetVoxel(500, AML::uvec3(vSize.x - 1, 0, vSize.z - 1));
    // mVolumeData.SetVoxel(500, AML::uvec3(vSize.x - 1, vSize.y - 1, 0));
    // mVolumeData.SetVoxel(500, AML::uvec3(vSize.x - 1, vSize.y - 1, vSize.z - 1));

    VolumeData::TransferFunction vTransfer(0.01f);
    std::cout << mVolumeData.GetDimensions().x << ' ' << mVolumeData.GetDimensions().y << ' '
              << mVolumeData.GetDimensions().z << std::endl;
    std::cout << "Generating volume hierarchi" << std::endl;
    mVolumeData.GenerateNTree(vTransfer, 0.01);
    std::cout << "Voxels: " << mVolumeData.VoxelCount() << " / "
              << mVolumeData.GetDimensions().x * mVolumeData.GetDimensions().y
                   * mVolumeData.GetDimensions().z
              << std::endl;
    std::cout << "Volume depth: " << mVolumeData.VolumeDepth() << std::endl;
    std::cout << "Inner nodes: " << mVolumeData.InnerCount() << std::endl;
    std::cout << "Leaf nodes: " << mVolumeData.LeafCount() << std::endl;

    mQueue = mRhi->RHIRetriveQueueManager()->GetCommandQueue(QueueManager::COMPUTE_BIT, false);

    SetupUp();

    mRenderThread = std::thread([this]() {
        FrameGraphExecuteData vData;
        vData.mContext = mRhiContext;
        vData.mMeshManager = &mMeshManager;
        vData.mSharedData = mSharedData.get();
        while (!mQuit) {
            Timer t(TimerData("render frame", "Renderer", {}));
            // RenderPassResource vResource;
            mFrameGraph.Execute(vData);
        }
    });
}

void Renderer::QuitJobs() {
    mQuit = true;
    if (mRenderThread.joinable())
        mRenderThread.join();
}