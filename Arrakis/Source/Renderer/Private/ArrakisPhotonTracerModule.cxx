#include "ArrakisPhotonTracerModule.h"

#include <functional>

#include "ArrakisFrameGraph.h"
#include "ArrakisFrameGraphBlackBoard.h"
#include "ArrakisFrameGraphBuilder.h"
#include "ArrakisModuleResource.h"
#include "RHI/Public/ArrakisCommandQueue.h"
#include "RHI/Public/ArrakisFrameGraphMutableResource.h"
#include "RHI/Public/ArrakisFrameGraphResource.h"
#include "RHI/Public/ArrakisRHI.h"
#include "RHI/Public/ArrakisRHIContext.h"

namespace ArrakisPhotonTracerModule
{
struct ArrakisPhotonTracerData
{
    ArrakisFrameGraphResource* mInput;
    ArrakisFrameGraphMutableResource* mOutput;
};
};  // namespace ArrakisPhotonTracerModule

void ArrakisPhotonTracerModule::AddPhotonTracerPass(
  ArrakisFrameGraph& aFrameGraph, const std::vector<ArrakisShaderTransformed*>& aShaders) {
    ArrakisModuleResources vResources(aShaders);
    const std::string vModuleName = "PhotonTracer";

    //TODO Store this better
    /*ArrakisFrameGraphBuilder::ModuleData* vModuleData = new ArrakisFrameGraphBuilder::ModuleData;

    const auto& vRenderPassData = aFrameGraph.AddCallBackPass<ArrakisPhotonTracerData>(
      vModuleName,
      [&](ArrakisFrameGraphBuilder& aBuilder,
          ArrakisCommandQueue* aQueue)  // Setup - Compile
      { *vModuleData = aBuilder.CreateResources(aQueue, aShaders); },
      [=](const ArrakisRenderPassResource& aResources,
          ArrakisCommandQueue* aQueue)                   //Execute
      {                                                  //DispatchPhotonTracer(aQueue, aResources);
          aQueue->Execute(vModuleData->mCommandBuffer);  //TODO too many pointers
          aQueue->WaitForIdle();
      },
      vResources);*/

    //return vRenderPassData.mOutput;
}

//High level description and ordering of draw commands
void ArrakisPhotonTracerModule::DispatchPhotonTracer(
  ArrakisCommandQueue* aQueue, const ArrakisRenderPassResource& aRenderPassResource) {
    //kick off rendering to RHI
    //DispatchComputeShader(aRenderContext, 64, 1, 1);
}