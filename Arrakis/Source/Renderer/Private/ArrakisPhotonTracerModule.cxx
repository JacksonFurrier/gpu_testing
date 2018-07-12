#include <functional>

#include "ArrakisPhotonTracerModule.h"
#include "ArrakisFrameGraph.h"
#include "ArrakisFrameGraphBlackBoard.h"
#include "RHI/Public/ArrakisFrameGraphResource.h"
#include "RHI/Public/ArrakisFrameGraphMutableResource.h"
#include "ArrakisFrameGraphBuilder.h"

namespace ArrakisPhotonTracerModule
{    
    struct ArrakisPhotonTracerData
    {
        ArrakisFrameGraphResource* mInput;
        ArrakisFrameGraphMutableResource* mOutput;
    };
};

ArrakisFrameGraphResource* ArrakisPhotonTracerModule::AddPhotonTracerPass(ArrakisFrameGraph& aFrameGraph, const std::vector<ArrakisShaderTransformed*>& aShaders)
{    
    const auto& vRenderPassData = aFrameGraph.AddCallBackPass<ArrakisPhotonTracerData>("PhotonTracer",
        [&](ArrakisFrameGraphBuilder& aBuilder) // Setup - Compile
        {
            aBuilder.CreateResources(aShaders);            
        },
        [=](const ArrakisPhotonTracerData& aData, const ArrakisRenderPassResource& aResources, ArrakisRenderContext* aRenderContext) //Execute
        {
            DispatchPhotonTracer(aRenderContext, aResources);
        }
    );

    return vRenderPassData.mOutput;
}

//High level description and ordering of draw commands
void ArrakisPhotonTracerModule::DispatchPhotonTracer(const ArrakisRenderContext* aRenderContext, const ArrakisRenderPassResource& aRenderPassResource)
{
    //kick off rendering to RHI
    //aRenderContext->RHIDispatchComputeShader(aRenderPassResource); //decide what to do here(dispatch shader or submit commandbuffer or run pipeline?)
    //ArrakisDispatchComputeShader();
}
