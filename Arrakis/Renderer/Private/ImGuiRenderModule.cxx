#include <functional>

#include "RHI/Public/FrameGraphMutableResource.h"
#include "RHI/Public/FrameGraphResource.h"
#include "Renderer/Public/FrameGraph.h"
#include "Renderer/Public/FrameGraphBlackBoard.h"
#include "Renderer/Public/FrameGraphBuilder.h"
#include "Renderer/Public/ImGuiRenderModule.h"

namespace ImGuiRenderModule
{
struct ImGuiRenderData
{
    FrameGraphResource* mInput;
    FrameGraphMutableResource* mOutput;
};
};  // namespace ImGuiRenderModule

void ImGuiRenderModule::RenderGui(FrameGraph& aFrameGraph,
                                         FrameGraphBlackBoard& aBlackBoard) {
}

FrameGraphResource* ImGuiRenderModule::AddRenderGuiPass(
  FrameGraph& aFrameGraph, ImGuiRenderData& aRenderData) {
    /*const auto& vRenderPassData = aFrameGraph.AddCallBackPass<ImGuiRenderData>("GuiRenderPass",
        [&](FrameGraphBuilder& aBuilder, ImGuiRenderData& aData)
        {
            FrameGraphResource* vResource = aBuilder.ReadInput(aRenderData.mInput);
            aData.mInput = (vResource) ? vResource : nullptr;

            FrameGraphMutableResource* vMutableResource = aBuilder.UseRenderTarget(aRenderData.mOutput);
            aData.mOutput = (vMutableResource) ? vMutableResource : nullptr;
        },
        [=](const ImGuiRenderData& aData, const RenderPassResource& aResources, RenderContext* aRenderContext)
        {
            DrawGui(aRenderContext, aResources);
        },
    );

    return vRenderPassData.mOutput;*/
    return nullptr;  //TODO
}

FrameGraphResource* ImGuiRenderModule::AddRenderGuiPass(
  FrameGraph& aFrameGraph, const std::vector<ShaderTransformed*>& aShaders) {
    //Decoupling data and process
    /*const auto& vRenderPassData = aFrameGraph.AddCallBackPass<ImGuiRenderData>("GuiRenderPass",
        [&](FrameGraphBuilder& aBuilder, ImGuiRenderData& aData) // Setup - Compile
        {
            FrameGraphResource* vResource = aBuilder.ReadInput(aShaders);            
            aData.mInput = ( vResource ) ? vResource : nullptr;

            FrameGraphMutableResource* vMutableResource = aBuilder.UseRenderTarget(aShaders);
            aData.mOutput = ( vMutableResource ) ? vMutableResource : nullptr;
        },
        [=](const ImGuiRenderData& aData, const RenderPassResource& aResources, RenderContext* aRenderContext) //Execution
        {
            DrawGui(aRenderContext, aResources);
        }
    );

    return vRenderPassData.mOutput;*/
    return nullptr;  //TODO
}

//High level description and ordering of draw commands
void ImGuiRenderModule::DrawGui(const RenderContext* aRenderContext,
                                       const RenderPassResource& aRenderPassResource) {
    //kick off rendering to RHI
}
