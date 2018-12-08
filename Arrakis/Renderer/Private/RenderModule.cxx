#include "Renderer/Public/RenderModule.h"

#include <cmath>
#include <functional>

#include "RHI/Public/CommandBuffer.h"
#include "RHI/Public/CommandQueue.h"
#include "RHI/Public/DescriptorWrite.h"
#include "RHI/Public/FrameGraphMutableResource.h"
#include "RHI/Public/FrameGraphResource.h"
#include "RHI/Public/RHI.h"
#include "RHI/Public/RHIContext.h"
#include "Renderer/Public/FrameGraph.h"
#include "Renderer/Public/FrameGraphBlackBoard.h"
#include "Renderer/Public/FrameGraphBuilder.h"
#include "Renderer/Public/MeshManager.h"
#include "Renderer/Public/ModuleResource.h"
#include "Renderer/Public/TmpSharedData.h"

#include "Core/Public/AML/Geometry.hpp"  // For testing
#include "Core/Public/Scene/Scene.h"

#include "Core/Public/Timer.h"
#include "Shaders/TmpGenerated/TestFrag.h"
#include "Shaders/TmpGenerated/TestVert.h"

#ifndef M_PI
#    define M_PI 3.14159265f
#endif

namespace RenderModule
{
struct RenderData
{
    FrameGraphResource* mInput;
    FrameGraphMutableResource* mOutput;
};
};  // namespace RenderModule

struct CameraData
{
    AML::vec3 mEyepos = AML::vec3(1, 1, -1);
    AML::vec3 mLookat = AML::vec3(0.5f);
};

void RenderModule::AddRenderPass(FrameGraph& aFrameGraph,
                                 SharedPtr<FrameGraphBuilder::ModuleData> vModuleData,
                                 SharedPtr<TestFrag> aTestFrag, SharedPtr<TestVert> aTestVert) {
    const std::string vModuleName = "Render";

    TestFragResources::param_block vParamBlock;  //TODO this should be somewhere else
    vParamBlock.options.x = 1;
    vParamBlock.options.z = 1;
    // vParamBlock.transfer.roptions = AML::vec4(-105, 15, 0.01, 0);
    // vParamBlock.transfer.goptions = AML::vec4(200, 50, 0.25, 0);
    // vParamBlock.transfer.boptions = AML::vec4(500, 200, 0.999999, 0);
    vParamBlock.transfer.roptions = AML::vec4(0, 0, 0, 1);
    vParamBlock.transfer.goptions = AML::vec4(0, 0, 0, 1);
    vParamBlock.transfer.boptions = AML::vec4(0, 0, 0, 1);
    vParamBlock.transfer.options = AML::ivec4(0);
    vParamBlock.transfer.minvalues = AML::vec4(0.5, 0.2, 0.35, 150);
    vParamBlock.transfer.maxvalues = AML::vec4(0.77, 0.5, 0.65, 155);
    vParamBlock.raysettings = AML::vec4(0.01, 0.005, 0.05, 0);

    auto vperspective = AML::Perspective(1920.f / 1080, 60.f * 3.14159265f / 180, 0.1f, 100.f);

    //TODO Store this better
    //FrameGraphBuilder::ModuleData* vModuleData = new FrameGraphBuilder::ModuleData;

    /*const auto& vRenderPassData =*/aFrameGraph.AddCallBackPass<RenderModule::RenderData>(
      vModuleName,
      [&vModuleData](FrameGraphBuildData& aData)  // Setup - Compile
      {
          Timer t(TimerData("Render module", "Builder", {}));
          vModuleData->mDescriptorWrite->Write();
          RenderContext* vContext = aData.mContext->getRendererContext();
          aData.mMeshManager->EnsureUploaded();
          vContext->RHISetPipeline(vModuleData->mPipeline.get());
          //vModuleData->mCommandBuffer = gDynamicRHI->RHICreateCommandBuffer(vContext->RHIGet);
          //TODO return a semaphore / fence
      },
      [vModuleData, aTestFrag, aTestVert, dummytimer = Timer(), cameraData = CameraData{},
       vParamBlock, vperspective, mElapsed = 0.0,
       mRotating = true](FrameGraphExecuteData& aData) mutable  //Execute
      {
          double vElapsed = std::exchange(mElapsed, dummytimer.GetElapsed());
          double timediff = mElapsed - vElapsed;
          Timer t(TimerData("Render module", "Renderer", {}));
          SharedEventQueue::WindowEvent event;
          while (aData.mSharedData->mEventQueue.PopEvent(event)) {
              if (auto featureevent = std::get_if<SharedEventQueue::Feature>(&event.mEvent);
                  featureevent != nullptr) {
                  if (*featureevent == SharedEventQueue::Feature::TOGGLE_TRANSMITTANCE) {
                      vParamBlock.options.z = 1 - vParamBlock.options.z;
                  }
                  else if (*featureevent == SharedEventQueue::Feature::TOGGLE_ROTATE) {
                      mRotating = !mRotating;
                  }
                  else if (*featureevent == SharedEventQueue::Feature::TOGGLE_TESTDATA) {
                      vParamBlock.options.w = 1 - vParamBlock.options.w;
                  }
                  else if (*featureevent == SharedEventQueue::Feature::TOGGLE_QUALITY) {
                      vParamBlock.options.x = 1 - vParamBlock.options.x;
                  }
                  else if (*featureevent == SharedEventQueue::Feature::TOGGLE_SEGMENTATION) {
                      vParamBlock.transfer.options.x ^=
                        TestFragResources::TransferSettings::SEGMENT_BIT;
                  }
              }
              else if (auto mouseevent =
                         std::get_if<SharedEventQueue::MouseMovement>(&event.mEvent);
                       mouseevent != nullptr) {
                  AML::vec2 relmovement =
                    mouseevent->mVector
                    / AML::vec2(1920.f, 1080);  //TODO screen resolution should be parameter
                  if (event.mButtonStates.mLeftMouseButton == 1) {
                      mRotating = false;
                      float vHorizontal = relmovement[0] * 2 * M_PI * 2;
                      float vVertical = -relmovement[1] * 2 * M_PI;
                      auto vSide =
                        AML::cross(cameraData.mLookat - cameraData.mEyepos, AML::vec3(0, 1, 0));
                      float angle =
                        acos(AML::dot(-AML::normalize(cameraData.mLookat - cameraData.mEyepos),
                                      AML::vec3(0, 1, 0)));
                      const float vRotateLimit = 0.01f;
                      vVertical =
                        std::max(vVertical, static_cast<float>(vRotateLimit * M_PI) - angle);
                      vVertical =
                        std::min(vVertical, static_cast<float>(M_PI - vRotateLimit * M_PI) - angle);
                      auto neyepos = AML::Translate(cameraData.mLookat)
                                     * AML::Rotate(vHorizontal, AML::vec3(0, 1, 0))
                                     * AML::Rotate(vVertical, vSide)
                                     * AML::Translate(-cameraData.mLookat)
                                     * AML::vec4(cameraData.mEyepos.x, cameraData.mEyepos.y,
                                                 cameraData.mEyepos.z, 1);
                      cameraData.mEyepos = AML::vec3(neyepos.x, neyepos.y, neyepos.z);
                  }
                  else if (event.mButtonStates.mMiddleMouseButton == 1) {
                      mRotating = false;
                      auto vDiff = cameraData.mEyepos - cameraData.mLookat;
                      auto vSpeed = AML::length(vDiff);
                      float vHorizontal = relmovement[0] * 2 * M_PI * 0.6 * vSpeed;
                      float vVertical = relmovement[1] * 2 * M_PI * 0.6 * vSpeed;
                      auto vUp = AML::vec3(0, 1, 0);
                      auto vSide =
                        AML::cross(cameraData.mLookat - cameraData.mEyepos, AML::vec3(0, 1, 0));
                      auto vMoved = vUp * vVertical + vSide * vHorizontal;
                      cameraData.mEyepos += vMoved;
                      cameraData.mLookat += vMoved;
                  }
              }
              else if (auto mousewheel = std::get_if<SharedEventQueue::MouseWheel>(&event.mEvent);
                       mousewheel != nullptr) {
                  auto settransfer = [&event, mousewheel](AML::vec4& options) {
                      //   if (event.mButtonStates.mButton_lctrl == 1) {  //set width
                      //       float vZoom = mousewheel->mValue;
                      //       float vZoomSpeed = 1.01;
                      //       options.y = pow(vZoomSpeed, vZoom) * options.y;
                      //   }
                      //   else {  //set origin
                      //       float vZoom = mousewheel->mValue;
                      //       float vZoomSpeed = 1.03;
                      //       options.x = pow(vZoomSpeed, vZoom) * options.x;
                      //   }
                      float vZoom = mousewheel->mValue;
                      float vZoomSpeed = 1.1;
                      options.w = pow(vZoomSpeed, vZoom) * options.w;
                  };
                  if (event.mButtonStates.mButton_1 == 1) {
                      settransfer(vParamBlock.transfer.roptions);
                  }
                  else if (event.mButtonStates.mButton_2 == 1) {
                      settransfer(vParamBlock.transfer.goptions);
                  }
                  else if (event.mButtonStates.mButton_3 == 1) {
                      settransfer(vParamBlock.transfer.boptions);
                  }
                  else if (event.mButtonStates.mButton_lshift == 1) {
                      float vZoom = mousewheel->mValue;
                      float vZoomSpeed = 1.1;
                      vParamBlock.raysettings *= pow(vZoomSpeed, vZoom);
                  }
                  else {
                      float vZoom = mousewheel->mValue;
                      float vZoomSpeed = 0.9;
                      auto vDiff = cameraData.mEyepos - cameraData.mLookat;
                      vDiff = pow(vZoomSpeed, vZoom) * vDiff;
                      cameraData.mEyepos = cameraData.mLookat + vDiff;
                  }
              }
          }

          if (mRotating) {
              auto neyepos =
                AML::Translate(cameraData.mLookat)
                * AML::Rotate(static_cast<float>(timediff * M_PI / 2), AML::vec3(0, 1, 0))
                * AML::Translate(-cameraData.mLookat)
                * AML::vec4(cameraData.mEyepos.x, cameraData.mEyepos.y, cameraData.mEyepos.z, 1);
              cameraData.mEyepos = AML::vec3(neyepos.x, neyepos.y, neyepos.z);
          }

          AML::mat4 mView = vperspective
                            * AML::LookAt(cameraData.mEyepos, cameraData.mLookat,
                                          AML::vec3(0, 1, 0), AML::vec3(0, 0, 1));
          //mat4 = AML::rotate(M_PI / 2, AML::vec3(0, 0, 1));
          SceneData sd;
          sd.mViewTransform = AML::ConvertToGl(mView);
          aTestVert->getSceneData()->UploadType<SceneData>(&sd, 1);

          vParamBlock.campos =
            AML::vec4(cameraData.mEyepos.x, cameraData.mEyepos.y, cameraData.mEyepos.z, 1);
          aTestFrag->getParamBlock()->UploadType<TestFragResources::param_block>(&vParamBlock, 1);

          RenderContext* vContext = aData.mContext->getRendererContext();
          vContext->RHIBeginFrame();

          CommandBuffer* vCommandBuffer = vContext->RHIGetFrameCommandBuffer();
          //vModuleData->mDescriptorWrite->Write();
          vCommandBuffer->BindDescriptorSets(
            vModuleData->mPipelineLayout.get(), vModuleData->mDescriptorSets,
            Pipeline::GRAPHICSPIPELINE, vModuleData->mDescriptorWrite.get());
          for (uint32_t i = 0; i < aData.mMeshManager->GetMeshCount(); ++i) {
              vContext->RHIDrawTriangleList(aData.mMeshManager->GetMesh(i)->mVertices.size(),
                                            aData.mMeshManager->GetMeshBuffer(i));
          }
          //vContext->RHIDrawTriangleList(aData.mMeshManager);
          //vContext->RHIResizeAllTransientBuffers(vCommandBuffer, 256);  // TODO : use events for it laters!

          vContext->RHIEndFrame();
      },
      vModuleData->mResources);

    //return vRenderPassData.mOutput;
}