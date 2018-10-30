#include "Renderer/Public/PhotonTracerModule.h"

#include <functional>

#include "RHI/Public/CommandQueue.h"
#include "RHI/Public/FrameGraphMutableResource.h"
#include "RHI/Public/FrameGraphResource.h"
#include "RHI/Public/RHI.h"
#include "RHI/Public/RHIContext.h"
#include "Renderer/Public/FrameGraph.h"
#include "Renderer/Public/FrameGraphBlackBoard.h"
#include "Renderer/Public/FrameGraphBuilder.h"
#include "Renderer/Public/ModuleResource.h"

namespace PhotonTracerModule
{
struct PhotonTracerData
{
    FrameGraphResource* mInput;
    FrameGraphMutableResource* mOutput;
};
};  // namespace PhotonTracerModule

void PhotonTracerModule::AddPhotonTracerPass(
  FrameGraph& aFrameGraph, const std::vector<ShaderTransformed*>& aShaders) {
    // ModuleResources vResources(aShaders);
    const std::string vModuleName = "PhotonTracer";

    //TODO Store this better
    /*FrameGraphBuilder::ModuleData* vModuleData = new FrameGraphBuilder::ModuleData;

    const auto& vRenderPassData = aFrameGraph.AddCallBackPass<PhotonTracerData>(
      vModuleName,
      [&](FrameGraphBuilder& aBuilder,
          CommandQueue* aQueue)  // Setup - Compile
      { *vModuleData = aBuilder.CreateResources(aQueue, aShaders); },
      [=](const RenderPassResource& aResources,
          CommandQueue* aQueue)                   //Execute
      {                                                  //DispatchPhotonTracer(aQueue, aResources);
          aQueue->Execute(vModuleData->mCommandBuffer);  //TODO too many pointers
          aQueue->WaitForIdle();
      },
      vResources);*/

    //return vRenderPassData.mOutput;
}

//High level description and ordering of draw commands
void PhotonTracerModule::DispatchPhotonTracer(
  CommandQueue* aQueue, const RenderPassResource& aRenderPassResource) {
    //kick off rendering to RHI
    //DispatchComputeShader(aRenderContext, 64, 1, 1);
}
