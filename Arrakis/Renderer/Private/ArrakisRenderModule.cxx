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

#include "Core/Public/Timer.h"
#include "Shaders/TmpGenerated/TestVert.h"

namespace ArrakisRenderModule
{
struct ArrakisRenderData
{
    ArrakisFrameGraphResource* mInput;
    ArrakisFrameGraphMutableResource* mOutput;
};
};  // namespace ArrakisRenderModule

void ArrakisRenderModule::AddRenderPass(ArrakisFrameGraph& aFrameGraph,
                                        ArrakisFrameGraphBuilder::ModuleData* vModuleData) {
    const std::string vModuleName = "Render";

    //TODO Store this better
    //ArrakisFrameGraphBuilder::ModuleData* vModuleData = new ArrakisFrameGraphBuilder::ModuleData;

    const auto& vRenderPassData = aFrameGraph.AddCallBackPass<ArrakisRenderData>(
      vModuleName,
      [&vModuleData](ArrakisFrameGraphBuildData& aData)  // Setup - Compile
      {
          Timer t(TimerData("Render module", "Builder", {}));
          vModuleData->mDescriptorWrite->Write();
          ArrakisRenderContext* vContext = aData.mContext->getRendererContext();
          aData.mMeshManager->EnsureUploaded();
          vContext->RHISetPipeline(vModuleData->mPipeline);
          //vModuleData->mCommandBuffer = gDynamicRHI->RHICreateCommandBuffer(vContext->RHIGet);
          //TODO return a semaphore / fence
      },
      [vModuleData,
       dummytimer = Timer()](ArrakisFrameGraphExecuteData& aData) mutable  //Execute
      {  //DispatchPhotonTracer(aQueue, aResources);
          //aQueue->Execute(vModuleData->mCommandBuffer);  //TODO too many pointers
          //aQueue->WaitForIdle();  //TODO use the semaphore / fence instead from the build stage
          Timer t(TimerData("Render module", "Renderer", {}));
          /*float fpi = static_cast<float>(3.14159265);
          float time = static_cast<float>(dummytimer.GetElapsed());
          float size = sinf(time / 2) * sinf(time / 2) + 1;
          const std::vector<Vertex> vertices = {
            {{0.0f, -0.5f * size, 0},
             {1.f - sinf(time) * sinf(time), sinf(time) * sinf(time), 0.0f}},
            {{0.5f * size, 0.5f * size, 0},
             {0.0f, sinf(time + fpi / 2) * sinf(time + fpi / 2),
              1.f - sinf(time + fpi / 2) * sinf(time + fpi / 2)}},
            {{-0.5f * size, 0.5f * size, 0},
             {1.f - sinf(time + fpi) * sinf(time + fpi), 0.0f,
              sinf(time + fpi) * sinf(time + fpi)}}};

          aVertexBuffer->UploadType<Vertex>(vertices);*/

          ArrakisRenderContext* vContext = aData.mContext->getRendererContext();
          vContext->RHIBeginFrame();

          ArrakisCommandBuffer* vCommandBuffer = vContext->RHIGetFrameCommandBuffer();
          //vModuleData->mDescriptorWrite->Write();
          vCommandBuffer->BindDescriptorSets(
            vModuleData->mPipelineLayout, vModuleData->mDescriptorSets,
            ArrakisPipeline::GRAPHICSPIPELINE, vModuleData->mDescriptorWrite);
          for (uint32_t i = 0; i < aData.mMeshManager->GetMeshCount(); ++i) {
              vContext->RHIDrawTriangleList(aData.mMeshManager->GetMesh(i)->mVertices.size(),
                                            aData.mMeshManager->GetMeshBuffer(i));
          }
          //vContext->RHIDrawTriangleList(aData.mMeshManager);
          //   vContext->RHIResizeAllTransientBuffers(vCommandBuffer,
          //                                          256);  // TODO : use events for it laters!

          vContext->RHIEndFrame();
      },
      vModuleData->mResources);

    //return vRenderPassData.mOutput;
}