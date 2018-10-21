#include "Renderer/Public/ArrakisRenderModule.h"

#include <cmath>
#include <functional>

#include "RHI/Public/ArrakisCommandBuffer.h"
#include "RHI/Public/ArrakisCommandQueue.h"
#include "RHI/Public/ArrakisDescriptorWrite.h"
#include "RHI/Public/ArrakisFrameGraphMutableResource.h"
#include "RHI/Public/ArrakisFrameGraphResource.h"
#include "RHI/Public/ArrakisRHI.h"
#include "RHI/Public/ArrakisRHIContext.h"
#include "Renderer/Public/ArrakisFrameGraph.h"
#include "Renderer/Public/ArrakisFrameGraphBlackBoard.h"
#include "Renderer/Public/ArrakisFrameGraphBuilder.h"
#include "Renderer/Public/ArrakisMeshManager.h"
#include "Renderer/Public/ArrakisModuleResource.h"
#include "Renderer/Public/TmpSharedData.h"

#include "Core/Public/AML/Geometry.hpp"  // For testing
#include "Core/Public/Scene/ArrakisScene.h"

#include "Core/Public/Timer.h"
#include "Shaders/TmpGenerated/TestFrag.h"
#include "Shaders/TmpGenerated/TestVert.h"

#ifndef M_PI
#    define M_PI 3.14159265f
#endif

namespace ArrakisRenderModule
{
struct ArrakisRenderData
{
    ArrakisFrameGraphResource* mInput;
    ArrakisFrameGraphMutableResource* mOutput;
};
};  // namespace ArrakisRenderModule

struct CameraData
{
    AML::vec3 mEyepos = AML::vec3(1, 1, -1);
    AML::vec3 mLookat = AML::vec3(0.5f);
};

void ArrakisRenderModule::AddRenderPass(ArrakisFrameGraph& aFrameGraph,
                                        SharedPtr<ArrakisFrameGraphBuilder::ModuleData> vModuleData,
                                        SharedPtr<TestFrag> aTestFrag,
                                        SharedPtr<TestVert> aTestVert) {
    const std::string vModuleName = "Render";

    TestFragResources::param_block vParamBlock;  //TODO this should be somewhere else
    vParamBlock.options.x = 1;
    vParamBlock.options.z = 1;
    vParamBlock.transfer.roptions = AML::vec4(-105, 15, 0.01, 0);
    vParamBlock.transfer.goptions = AML::vec4(200, 50, 0.25, 0);
    vParamBlock.transfer.boptions = AML::vec4(500, 200, 0.999999, 0);
    vParamBlock.transfer.options = AML::ivec4(0);
    vParamBlock.transfer.minvalues = AML::vec4(0.5, 0.2, 0.35, 150);
    vParamBlock.transfer.maxvalues = AML::vec4(0.77, 0.5, 0.65, 155);
    vParamBlock.raysettings = AML::vec4(0.01, 0.005, 0.05, 0);

    auto vperspective = AML::Perspective(1920.f / 1080, 60.f * 3.14159265f / 180, 0.1f, 100.f);

    //TODO Store this better
    //ArrakisFrameGraphBuilder::ModuleData* vModuleData = new ArrakisFrameGraphBuilder::ModuleData;

    /*const auto& vRenderPassData =*/aFrameGraph.AddCallBackPass<
      ArrakisRenderModule::ArrakisRenderData>(
      vModuleName,
      [&vModuleData](ArrakisFrameGraphBuildData& aData)  // Setup - Compile
      {
          Timer t(TimerData("Render module", "Builder", {}));
          vModuleData->mDescriptorWrite->Write();
          ArrakisRenderContext* vContext = aData.mContext->getRendererContext();
          aData.mMeshManager->EnsureUploaded();
          vContext->RHISetPipeline(vModuleData->mPipeline.get());
          //vModuleData->mCommandBuffer = gDynamicRHI->RHICreateCommandBuffer(vContext->RHIGet);
          //TODO return a semaphore / fence
      },
      [vModuleData, aTestFrag, aTestVert, dummytimer = Timer(), cameraData = CameraData{},
       vParamBlock, vperspective, mElapsed = 0.0,
       mRotating = true](ArrakisFrameGraphExecuteData& aData) mutable  //Execute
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
                      if (event.mButtonStates.mButton_lctrl == 1) {  //set width
                          float vZoom = mousewheel->mValue;
                          float vZoomSpeed = 1.01;
                          options.y = pow(vZoomSpeed, vZoom) * options.y;
                      }
                      else {  //set origin
                          float vZoom = mousewheel->mValue;
                          float vZoomSpeed = 1.03;
                          options.x = pow(vZoomSpeed, vZoom) * options.x;
                      }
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
          ArrakisSceneData sd;
          sd.mViewTransform = AML::ConvertToGl(mView);
          aTestVert->getSceneData()->UploadType<ArrakisSceneData>(&sd, 1);

          vParamBlock.campos =
            AML::vec4(cameraData.mEyepos.x, cameraData.mEyepos.y, cameraData.mEyepos.z, 1);
          aTestFrag->getParamBlock()->UploadType<TestFragResources::param_block>(&vParamBlock, 1);

          ArrakisRenderContext* vContext = aData.mContext->getRendererContext();
          vContext->RHIBeginFrame();

          ArrakisCommandBuffer* vCommandBuffer = vContext->RHIGetFrameCommandBuffer();
          //vModuleData->mDescriptorWrite->Write();
          vCommandBuffer->BindDescriptorSets(
            vModuleData->mPipelineLayout.get(), vModuleData->mDescriptorSets,
            ArrakisPipeline::GRAPHICSPIPELINE, vModuleData->mDescriptorWrite.get());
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