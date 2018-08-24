#include "ArrakisRenderModule.h"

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
      [&vModuleData](ArrakisFrameGraphBuilder& aBuilder, ArrakisRHIContext* aContext,
                     ArrakisCommandQueue* aQueue)  // Setup - Compile
      {
          ArrakisRenderContext* vContext = aContext->getRendererContext();
          vContext->RHISetPipeline(vModuleData->mPipeline);
          //vModuleData->mCommandBuffer = gDynamicRHI->RHICreateCommandBuffer(vContext->RHIGet);
          //TODO return a semaphore / fence
      },
      [&vModuleData](const ArrakisRenderPassResource& aResources, ArrakisRHIContext* aContext,
                     ArrakisCommandQueue* aQueue)  //Execute
      {                                            //DispatchPhotonTracer(aQueue, aResources);
          //aQueue->Execute(vModuleData->mCommandBuffer);  //TODO too many pointers
          //aQueue->WaitForIdle();  //TODO use the semaphore / fence instead from the build stage
          ArrakisRenderContext* vContext = aContext->getRendererContext();
          vContext->RHIBeginFrame();
          vContext->RHIEndFrame();
      },
      vModuleData->mResources);

    //return vRenderPassData.mOutput;
}