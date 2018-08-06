#include <functional>

#include "ArrakisPhotonTracerModule.h"
#include "ArrakisFrameGraph.h"
#include "ArrakisFrameGraphBlackBoard.h"
#include "RHI/Public/ArrakisFrameGraphResource.h"
#include "RHI/Public/ArrakisFrameGraphMutableResource.h"
#include "RHI/Public/ArrakisRHI.h"
#include "RHI/Public/ArrakisRHIContext.h"
#include "ArrakisFrameGraphBuilder.h"


namespace ArrakisPhotonTracerModule
{    
    struct ArrakisPhotonTracerData
    {
        ArrakisFrameGraphResource* mInput;
        ArrakisFrameGraphMutableResource* mOutput;
    };
};

ArrakisModule ArrakisPhotonTracerModule::AddPhotonTracerPass(ArrakisFrameGraph& aFrameGraph, const std::vector<ArrakisShaderTransformed*>& aShaders)
{
    const std::string vModuleName = "PhotonTracer";
    const auto& vRenderPassData = aFrameGraph.AddCallBackPass<ArrakisPhotonTracerData>(vModuleName,
        [&](ArrakisFrameGraphBuilder& aBuilder) // Setup - Compile
        {
            aBuilder.CreateResources(aShaders);            
        },
        [=](const ArrakisPhotonTracerData& aData, const ArrakisRenderPassResource& aResources, ArrakisRenderContext* aRenderContext) //Execute
        {
            DispatchPhotonTracer(aRenderContext, aResources);
        }
    );
    ArrakisModule ret{vModuleName, vRenderPassData.mInput, vRenderPassData.mOutput};

    //return vRenderPassData.mOutput;
    return ret;
}

//High level description and ordering of draw commands
void ArrakisPhotonTracerModule::DispatchPhotonTracer(const ArrakisRenderContext* aRenderContext, const ArrakisRenderPassResource& aRenderPassResource)
{
    //kick off rendering to RHI
    DispatchComputeShader(aRenderContext, 64, 1, 1);
}
