#include "ArrakisFrameGraphBuilder.h"

#include "RHI/Public/ArrakisDynamicRHI.h"
#include "RHI/Public/ArrakisShaderTransformed.h"
#include "RHI/Public/ArrakisFrameGraphMutableResource.h"
//#include "Renderer/Public/ArrakisFrameGraph.h"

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

    void CreateResources(const std::vector<ArrakisShaderTransformed*>& aShaders) //allocate buffers, desc sets, layouts etc
    {       
        uint32_t vTotalDescCount = 0;
        for(const auto shader : aShaders)
        {
            vTotalDescCount += shader->mDescriptorCount;
        }
        auto vDescriptorPool = gDynamicRHI->RHICreateDescriptorPool(vTotalDescCount); //ad type checking here!

        std::vector<ArrakisDescriptorSetLayout*> vDescSetLayouts(vTotalDescCount); //support only one descset per shader?

        bool vHasGraphicsShader = false; //set them later
        bool vHasComputeShader = false; //set them later
    
        for(const auto shader : aShaders)
        {
            //traverse all resources and map descriptor types
            std::vector<ArrakisBufferType> vBufferTypes;
            auto* vInputResource = shader->GetInput();
            while(vInputResource != nullptr)
            {
                if(ArrakisBuffer* vBuffer = dynamic_cast<ArrakisBuffer*>(vInputResource); vBuffer != nullptr)
                {
                    vBufferTypes.emplace_back(vBuffer->GetType());
                }
                vInputResource = vInputResource->mNext;
            }

            auto* vOutPutResource = shader->GetOutput();
            while(vOutPutResource != nullptr)
            {        
                if(ArrakisBuffer* vBuffer = dynamic_cast<ArrakisBuffer*>(vOutPutResource); vBuffer != nullptr)
                {
                    vBufferTypes.emplace_back(vBuffer->GetType());
                }
                vOutPutResource = vOutPutResource->mNext;
            }            
            auto vDescSetLayout = gDynamicRHI->RHICreateDescriptorSetLayout(shader->mDescriptorCount, vBufferTypes, shader->GetStage());// will need better design!
            vDescSetLayouts.emplace_back(vDescSetLayout);

            //traverse resources and allocate them
            vInputResource = shader->GetInput();
            while(vInputResource != nullptr)
            {
                if(ArrakisBuffer* vBuffer = dynamic_cast<ArrakisBuffer*>(vInputResource); vBuffer != nullptr)
                {
                    const uint32_t vDescSetCount = shader->mDescriptorCount;
                    gDynamicRHI->RHICreateDescriptorSet(vDescriptorPool, vDescSetLayout, vDescSetCount);
                    //gDynamicRHI->RHICreateBuffer(vBuffer->GetType(), vBuffer->mDescriptorIndex, vBuffer->mBindingIndex);
                    //it is auto allocated from shader
                }
                vInputResource = vInputResource->mNext;
            }

            vOutPutResource = shader->GetOutput();
            while(vOutPutResource != nullptr)
            {        
                if(ArrakisBuffer* vBuffer = dynamic_cast<ArrakisBuffer*>(vOutPutResource); vBuffer != nullptr)
                {
                    //gDynamicRHI->RHICreateBuffer(vBuffer->GetType(), vBuffer->mDescriptorIndex, vBuffer->mBindingIndex);
                    //it is auto allocated from shader
                }
                vOutPutResource = vOutPutResource->mNext;
            }

            auto vPipelineLayout = gDynamicRHI->RHICreatePipelineLayout(vDescSetLayouts);   //This should be vDescSetLayout (???)
            auto vShaderStage = gDynamicRHI->RHICreateShaderStage(shader);
            auto vPipeline = gDynamicRHI->RHICreatePipeline(vPipelineLayout, vShaderStage);
        }

        //good question here how these shall be created?
        if(vHasGraphicsShader)
            gDynamicRHI->RHICreateRenderPass();
        
        // if()
        //     gDynamicRHI->RHICreateFrameBuffers(); //Discuss with Zalan
        // else
        //     gDynamicRHI->RHICreateFrameBuffer();  //Discuss with Zalan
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
