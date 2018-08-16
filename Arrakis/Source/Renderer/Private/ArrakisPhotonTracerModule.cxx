#include <functional>

#include "ArrakisPhotonTracerModule.h"
#include "ArrakisFrameGraph.h"
#include "ArrakisFrameGraphBlackBoard.h"
#include "RHI/Public/ArrakisFrameGraphResource.h"
#include "RHI/Public/ArrakisFrameGraphMutableResource.h"
#include "RHI/Public/ArrakisRHI.h"
#include "RHI/Public/ArrakisRHIContext.h"
#include "ArrakisFrameGraphBuilder.h"
#include "ArrakisModuleResource.h"

namespace ArrakisPhotonTracerModule
{    
    struct ArrakisPhotonTracerData
    {
        ArrakisFrameGraphResource* mInput;
        ArrakisFrameGraphMutableResource* mOutput;
    };
};

void ArrakisPhotonTracerModule::AddPhotonTracerPass(ArrakisFrameGraph& aFrameGraph, const std::vector<ArrakisShaderTransformed*>& aShaders)
{
    ArrakisModuleResources vResources(aShaders);
    const std::string vModuleName = "PhotonTracer";
    const auto& vRenderPassData = aFrameGraph.AddCallBackPass<ArrakisPhotonTracerData>(vModuleName,
        [&](ArrakisFrameGraphBuilder& aBuilder) // Setup - Compile
        {
            aBuilder.CreateResources(aShaders);            
        },
        [=](const ArrakisRenderPassResource& aResources, ArrakisRenderContext* aRenderContext) //Execute
        {
            DispatchPhotonTracer(aRenderContext, aResources);
        },
        vResources
    );

    //return vRenderPassData.mOutput;
}

//High level description and ordering of draw commands
void ArrakisPhotonTracerModule::DispatchPhotonTracer(const ArrakisRenderContext* aRenderContext, const ArrakisRenderPassResource& aRenderPassResource)
{
    //kick off rendering to RHI
    DispatchComputeShader(aRenderContext, 64, 1, 1);
}
