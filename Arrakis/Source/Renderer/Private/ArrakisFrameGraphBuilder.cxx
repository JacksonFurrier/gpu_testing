#include "ArrakisFrameGraphBuilder.h"

#include "RHI/Public/ArrakisDynamicRHI.h"
#include "RHI/Public/ArrakisShaderTransformed.h"
#include "RHI/Public/ArrakisFrameGraphMutableResource.h"

class ArrakisFrameGraphBuilderImpl
{
public:
    ArrakisFrameGraphBuilderImpl()
    {
    }

    bool CheckCompatibility(const ArrakisShaderTransformed* aCurrShader, const ArrakisShaderTransformed* aNextShader) const
    {
        if (aCurrShader->GetStage() == ArrakisShaderStage::COMPUTE || aNextShader->GetStage() == ArrakisShaderStage::COMPUTE) //support pure compute Queues
            return true;

        if(aCurrShader->GetStage() == aNextShader->GetStage()) //we dont support multiple shaders in one stage yet, TODO: Primitive shaders opn VEGA        
            return false;
        
        return true; //TODO: check correct order of shaders
    }

    bool CheckShaderIO(const ArrakisShaderTransformed* aCurrShader, const ArrakisShaderTransformed* aNextShader) const
    {
        //logic for matching inputs and outputs for shaders, Async computes complicates things
        //currently we assume that they are in correct order to ease traversal TODO: General order of inputs/outputs
        ArrakisFrameGraphResource* vCurrShaderRes = aCurrShader->GetInput();
        while(vCurrShaderRes != nullptr)
        {
            ArrakisFrameGraphResource* vNextShaderRes = aNextShader->GetInput();
            if(vCurrShaderRes->mAlignment != vNextShaderRes->mAlignment) //We don't care what type are u trying to use to write but alignment shall be the same
            {
                return false;
            }
            vCurrShaderRes = vNextShaderRes;
            vNextShaderRes = vNextShaderRes->mNext;
        }

        return true;
    }

    ArrakisFrameGraphResource* ReadInput(const std::vector<ArrakisShaderTransformed*>& aShaders)
    {
        using tShader = ArrakisShaderTransformed;
        ArrakisFrameGraphResource* vInput = (aShaders.empty()) ? aShaders[0]->GetInput() : nullptr; //hopefully they are in order

        if(aShaders.size() > 1)
        {
            for (uint32_t i = 0; i < aShaders.size() - 1; ++i)
            {
                const tShader* vCurrShader = aShaders[i];
                const tShader* vNextShader = aShaders[i + 1];

                if(!CheckCompatibility(vCurrShader, vNextShader) || !CheckShaderIO(vCurrShader, vNextShader)) //lazy
                {
                    return nullptr;
                }
            }
        }
   
        return vInput ? vInput : nullptr;
    }

    ArrakisFrameGraphMutableResource* UseRenderTarget(const std::vector<ArrakisShaderTransformed*>& aShaders) //here emit WriteDescriptorSets, CreatePipelineLayouts!
    {
        return nullptr;
    }

    void Build(const ArrakisFrameGraph& aFrameGraph)
    {
        
    }

    void CreateResources(const std::vector<ArrakisShaderTransformed*>& aShaders)
    {        
        auto* vInputResource = shader->GetInput();
        while(vInputResource != nullptr)
        {
            if(ArrakisBuffer* vBuffer = dynamic_cast<ArrakisBuffer*>(vInputResource); vBuffer != nullptr)
            { 
                gDynamicRHI->RHICreateBuffer<>(vBuffer->GetType); //how to set size? how to wire in RHI?
            }
            vInputResource = vInputResource.mNext;
        }

        auto* vOutPutResource = shader->GetOutput();
        while(vOutPutResource != nullptr)
        {        
            if(dynamic_cast<ArrakisBuffer*>(vOutPutResource))
            {
                gDynamicRHI->RHICreateBuffer();
            }
            vOutPutResource = vOutPutResource.mNext;
        }

        //finished here
    }

};


ArrakisFrameGraphBuilder::ArrakisFrameGraphBuilder()
    : mImpl(std::make_shared<ArrakisFrameGraphBuilderImpl>())
{
}

ArrakisFrameGraphResource* ArrakisFrameGraphBuilder::ReadInput(ArrakisFrameGraphResource* aInput)
{
    //TODO
    return nullptr;
}

ArrakisFrameGraphMutableResource* ArrakisFrameGraphBuilder::UseRenderTarget(ArrakisFrameGraphMutableResource * aRenderTarget )
{
    //TODO
    return nullptr;
}

ArrakisFrameGraphResource* ArrakisFrameGraphBuilder::ReadInput(const std::vector<ArrakisShaderTransformed*>& aShaders)
{
    return mImpl->ReadInput(aShaders);
}

ArrakisFrameGraphMutableResource* ArrakisFrameGraphBuilder::UseRenderTarget(const std::vector<ArrakisShaderTransformed*>& aShaders)
{
    return mImpl->UseRenderTarget(aShaders);
}

void ArrakisFrameGraphBuilder::CreateResources(const std::vector<ArrakisShaderTransformed*>& aShaders) const
{
    mImpl->CreateResources(aShaders);
}

void ArrakisFrameGraphBuilder::Build(const ArrakisFrameGraph& aFrameGraph)
{
    mImpl->Build(aFrameGraph);
}
