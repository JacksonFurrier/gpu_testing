#include <functional>

#include "RHI/Public/ArrakisFrameGraphMutableResource.h"
#include "RHI/Public/ArrakisFrameGraphResource.h"
#include "Renderer/Public/ArrakisFrameGraph.h"
#include "Renderer/Public/ArrakisFrameGraphBlackBoard.h"
#include "Renderer/Public/ArrakisFrameGraphBuilder.h"
#include "Renderer/Public/ArrakisImGuiRenderModule.h"

namespace ArrakisImGuiRenderModule
{
struct ArrakisImGuiRenderData
{
    ArrakisFrameGraphResource* mInput;
    ArrakisFrameGraphMutableResource* mOutput;
};
};  // namespace ArrakisImGuiRenderModule

void ArrakisImGuiRenderModule::RenderGui(ArrakisFrameGraph& aFrameGraph,
                                         ArrakisFrameGraphBlackBoard& aBlackBoard) {
}

ArrakisFrameGraphResource* ArrakisImGuiRenderModule::AddRenderGuiPass(
  ArrakisFrameGraph& aFrameGraph, ArrakisImGuiRenderData& aRenderData) {
    /*const auto& vRenderPassData = aFrameGraph.AddCallBackPass<ArrakisImGuiRenderData>("GuiRenderPass",
        [&](ArrakisFrameGraphBuilder& aBuilder, ArrakisImGuiRenderData& aData)
        {
            ArrakisFrameGraphResource* vResource = aBuilder.ReadInput(aRenderData.mInput);
            aData.mInput = (vResource) ? vResource : nullptr;

            ArrakisFrameGraphMutableResource* vMutableResource = aBuilder.UseRenderTarget(aRenderData.mOutput);
            aData.mOutput = (vMutableResource) ? vMutableResource : nullptr;
        },
        [=](const ArrakisImGuiRenderData& aData, const ArrakisRenderPassResource& aResources, ArrakisRenderContext* aRenderContext)
        {
            DrawGui(aRenderContext, aResources);
        },
    );

    return vRenderPassData.mOutput;*/
    return nullptr;  //TODO
}

ArrakisFrameGraphResource* ArrakisImGuiRenderModule::AddRenderGuiPass(
  ArrakisFrameGraph& aFrameGraph, const std::vector<ArrakisShaderTransformed*>& aShaders) {
    //Decoupling data and process
    /*const auto& vRenderPassData = aFrameGraph.AddCallBackPass<ArrakisImGuiRenderData>("GuiRenderPass",
        [&](ArrakisFrameGraphBuilder& aBuilder, ArrakisImGuiRenderData& aData) // Setup - Compile
        {
            ArrakisFrameGraphResource* vResource = aBuilder.ReadInput(aShaders);            
            aData.mInput = ( vResource ) ? vResource : nullptr;

            ArrakisFrameGraphMutableResource* vMutableResource = aBuilder.UseRenderTarget(aShaders);
            aData.mOutput = ( vMutableResource ) ? vMutableResource : nullptr;
        },
        [=](const ArrakisImGuiRenderData& aData, const ArrakisRenderPassResource& aResources, ArrakisRenderContext* aRenderContext) //Execution
        {
            DrawGui(aRenderContext, aResources);
        }
    );

    return vRenderPassData.mOutput;*/
    return nullptr;  //TODO
}

//High level description and ordering of draw commands
void ArrakisImGuiRenderModule::DrawGui(const ArrakisRenderContext* aRenderContext,
                                       const ArrakisRenderPassResource& aRenderPassResource) {
    //kick off rendering to RHI
}
