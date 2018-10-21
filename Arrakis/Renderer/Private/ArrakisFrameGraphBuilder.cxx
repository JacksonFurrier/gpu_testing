#include "Renderer/Public/ArrakisFrameGraphBuilder.h"

#include "RHI/Public/ArrakisCommandBuffer.h"
#include "RHI/Public/ArrakisDynamicRHI.h"
#include "RHI/Public/ArrakisFrameGraphMutableResource.h"
#include "RHI/Public/ArrakisRHIContext.h"
#include "RHI/Public/ArrakisShaderTransformed.h"
//#include "Renderer/Public/ArrakisFrameGraph.h"

class ArrakisFrameGraphBuilderImpl
{
  public:
    ArrakisFrameGraphBuilderImpl() {}

    bool CheckCompatibility(const ArrakisShaderTransformed* aCurrShader,
                            const ArrakisShaderTransformed* aNextShader) const {
        if (aCurrShader->GetStage() == ArrakisShaderStage::COMPUTE
            || aNextShader->GetStage()
                 == ArrakisShaderStage::COMPUTE)  //support pure compute Queues
            return true;

        if (
          aCurrShader->GetStage()
          == aNextShader
               ->GetStage())  //we dont support multiple shaders in one stage yet, TODO: Primitive shaders opn VEGA
            return false;

        return true;  //TODO: check correct order of shaders
    }

    bool CheckShaderIO(const ArrakisShaderTransformed* aCurrShader,
                       const ArrakisShaderTransformed* aNextShader) const {
        //logic for matching inputs and outputs for shaders, Async computes complicates things
        //currently we assume that they are in correct order to ease traversal TODO: General order of inputs/outputs
        ArrakisFrameGraphResource* vCurrShaderRes = aCurrShader->GetInput();
        while (vCurrShaderRes != nullptr) {
            ArrakisFrameGraphResource* vNextShaderRes = aNextShader->GetInput();
            if (
              vCurrShaderRes->mAlignment
              != vNextShaderRes
                   ->mAlignment)  //We don't care what type are u trying to use to write but alignment shall be the same
            {
                return false;
            }
            vCurrShaderRes = vNextShaderRes;
            vNextShaderRes = vNextShaderRes->mNext;
        }

        return true;
    }

    ArrakisFrameGraphResource* ReadInput(
      const std::vector<SharedPtr<ArrakisShaderTransformed>>& aShaders) {
        using tShader = ArrakisShaderTransformed;
        ArrakisFrameGraphResource* vInput =
          (aShaders.empty()) ? aShaders[0]->GetInput() : nullptr;  //hopefully they are in order

        if (aShaders.size() > 1) {
            for (uint32_t i = 0; i < aShaders.size() - 1; ++i) {
                const tShader* vCurrShader = aShaders[i].get();
                const tShader* vNextShader = aShaders[i + 1].get();

                if (!CheckCompatibility(vCurrShader, vNextShader)
                    || !CheckShaderIO(vCurrShader, vNextShader))  //lazy
                {
                    return nullptr;
                }
            }
        }

        return vInput ? vInput : nullptr;
    }

    ArrakisFrameGraphMutableResource* UseRenderTarget(
      const std::vector<SharedPtr<ArrakisShaderTransformed>>&
        aShaders)  //here emit WriteDescriptorSets, CreatePipelineLayouts!
    {
        return nullptr;
    }

    void Build(const ArrakisFrameGraph& aFrameGraph) {}

    SharedPtr<ArrakisFrameGraphBuilder::ModuleData> Build(
      ArrakisDynamicRHI* aRhi, ArrakisRHIContext* aContext,
      const std::vector<SharedPtr<ArrakisShaderTransformed>>& aShaders) {
        // ArrakisRenderContext* vRenderContext = aContext->getRendererContext();
        //Queue is only used for building, it containes the command pool (might be changed later)
        return CreateResources(aRhi, aContext, aShaders);
    }

    SharedPtr<ArrakisFrameGraphBuilder::ModuleData> CreateResources(
      ArrakisDynamicRHI* aRhi, ArrakisRHIContext* aContext,
      const std::vector<SharedPtr<ArrakisShaderTransformed>>&
        aShaders)  //allocate buffers, desc sets, layouts etc
    {
        uint32_t vTotalDescCount = 0;
        ArrakisPipeline::PipelineType vPipelineType = ArrakisPipeline::GRAPHICSPIPELINE;
        if (aShaders.size() == 1 && aShaders[0]->GetStage() == ArrakisShaderStage::COMPUTE)
            vPipelineType = ArrakisPipeline::COMPUTEPIPELINE;
        vTotalDescCount = aShaders.size();  //one set / shader
        /*for(const auto shader : aShaders)
        {
            vTotalDescCount += shader->mDescriptorCount;
        }*/
        auto vDescriptorPool =
          aRhi->RHICreateDescriptorPool(vTotalDescCount);  //ad type checking here!

        std::vector<UniquePtr<ArrakisDescriptorSetLayout>>
          vDescSetLayouts;  //(vTotalDescCount); //support only one descset per shader?
        std::vector<ArrakisDescriptorSet*> vDescSets;
        std::vector<UniquePtr<ArrakisShaderStageInfo>> vShaderStageInfos;

        // bool vHasGraphicsShader = false;  //set them later
        // bool vHasComputeShader = false;   //set them later

        auto vWrites = aRhi->RHICreateDescriptorWrite();

        for (const auto shader : aShaders)  //inout resources
        {
            //traverse all resources and map descriptor types
            std::vector<ArrakisBufferType> vBufferTypes;
            auto* vInputResource = shader->GetInput();
            while (vInputResource != nullptr) {
                if (ArrakisBuffer* vBuffer = dynamic_cast<ArrakisBuffer*>(vInputResource);
                    vBuffer != nullptr) {
                    vBufferTypes.emplace_back(vBuffer->GetType());
                }
                vInputResource = vInputResource->mNext;
            }

            auto* vOutPutResource = shader->GetOutput();
            while (vOutPutResource != nullptr) {
                if (ArrakisBuffer* vBuffer = dynamic_cast<ArrakisBuffer*>(vOutPutResource);
                    vBuffer != nullptr) {
                    vBufferTypes.emplace_back(vBuffer->GetType());
                }
                vOutPutResource = vOutPutResource->mNext;
            }

            auto* vInoutResource = shader->GetInout();
            while (vInoutResource != nullptr) {
                if (ArrakisBuffer* vBuffer = dynamic_cast<ArrakisBuffer*>(vInoutResource);
                    vBuffer != nullptr) {
                    vBufferTypes.emplace_back(vBuffer->GetType());
                }
                vInoutResource = vInoutResource->mNext;
            }
            auto vDescSetLayout = aRhi->RHICreateDescriptorSetLayout(
              shader->mBindingCount, vBufferTypes, shader->GetStage());  // will need better design!

            //const uint32_t vDescSetCount = shader->mDescriptorCount;
            auto vDescriptorSet =
              aRhi->RHICreateDescriptorSet(vDescriptorPool.get(), vDescSetLayout.get(), 1);
            vDescSets.push_back(vDescriptorSet);

            //traverse resources and allocate them
            vInputResource = shader->GetInput();
            while (vInputResource != nullptr) {
                if (ArrakisBuffer* vBuffer = dynamic_cast<ArrakisBuffer*>(vInputResource);
                    vBuffer != nullptr) {
                    //aRhi->RHICreateBuffer(vBuffer->GetType(), vBuffer->mDescriptorIndex, vBuffer->mBindingIndex);
                    //it is auto allocated from shader
                    vWrites->Add(vDescriptorSet, vBuffer);
                }
                vInputResource = vInputResource->mNext;
            }

            vOutPutResource = shader->GetOutput();
            while (vOutPutResource != nullptr) {
                if (ArrakisBuffer* vBuffer = dynamic_cast<ArrakisBuffer*>(vOutPutResource);
                    vBuffer != nullptr) {
                    //aRhi->RHICreateBuffer(vBuffer->GetType(), vBuffer->mDescriptorIndex, vBuffer->mBindingIndex);
                    //it is auto allocated from shader
                    vWrites->Add(vDescriptorSet, vBuffer);
                }
                vOutPutResource = vOutPutResource->mNext;
            }

            vInoutResource = shader->GetInout();
            while (vInoutResource != nullptr) {
                if (ArrakisBuffer* vBuffer = dynamic_cast<ArrakisBuffer*>(vInoutResource);
                    vBuffer != nullptr) {
                    //aRhi->RHICreateBuffer(vBuffer->GetType(), vBuffer->mDescriptorIndex, vBuffer->mBindingIndex);
                    //it is auto allocated from shader
                    vWrites->Add(vDescriptorSet, vBuffer);
                }
                vInoutResource = vInoutResource->mNext;
            }

            vDescSetLayouts.emplace_back(std::move(vDescSetLayout));

            auto vShaderStage = aRhi->RHICreateShaderStage(shader.get());
            vShaderStageInfos.emplace_back(std::move(vShaderStage));
        }
        auto vPipelineLayout = aRhi->RHICreatePipelineLayout(vDescSetLayouts);
        auto vPipeline = aRhi->RHICreatePipeline(aContext, vPipelineType, vPipelineLayout.get(),
                                                 std::move(vShaderStageInfos));

        //vWrites->Write();

        // auto vCommandBuffer =
        //   aRhi->RHICreateCommandBuffer(aQueue);  //TODO use graphics queue
        // vCommandBuffer->setDescriptorWrite(vWrites);
        /*vCommandBuffer->StartRecording(ArrakisCommandBuffer::RENDER_PASS_CONTINUE);

        vCommandBuffer->BindPipeline(vPipeline);
        vCommandBuffer->BindDescriptorSet(vPipelineLayout, vDescSets);
        vCommandBuffer->Dispatch(1, 1, 1);
        vCommandBuffer->FinishRecording();*/
        //good question here how these shall be created?
        //if(vHasGraphicsShader)
        //    aRhi->RHICreateRenderPass();

        // if()
        //     aRhi->RHICreateFrameBuffers(); //Discuss with Zalan
        // else
        //     aRhi->RHICreateFrameBuffer();  //Discuss with Zalan
        SharedPtr<ArrakisFrameGraphBuilder::ModuleData> vData =
          makeShared<ArrakisFrameGraphBuilder::ModuleData>();
        vData->mCommandBuffer = nullptr;
        vData->mPipelineLayout = std::move(vPipelineLayout);
        vData->mPipeline = std::move(vPipeline);
        vData->mDescriptorPool = std::move(vDescriptorPool);
        // if (vDescSetLayouts.size() == 1)
        //     vData->mDescriptorSetLayout = vDescSetLayouts[0];
        // else
        vData->mDescriptorSetLayouts = std::move(vDescSetLayouts);  //copy the whole vector ?
        // if (vDescSets.size() == 1)
        //     vData->mDescriptorSets = vDescSets[0];
        // else
        vData->mDescriptorSets = vDescSets;  //copy the whole vector ?
        vData->mDescriptorWrite = std::move(vWrites);
        vData->mResources = ArrakisModuleResources(aShaders);
        return vData;
    }
};

ArrakisFrameGraphBuilder::ArrakisFrameGraphBuilder()
  : mImpl(std::make_shared<ArrakisFrameGraphBuilderImpl>()) {
}

ArrakisFrameGraphResource* ArrakisFrameGraphBuilder::ReadInput(ArrakisFrameGraphResource* aInput) {
    //TODO
    return nullptr;
}

ArrakisFrameGraphMutableResource* ArrakisFrameGraphBuilder::UseRenderTarget(
  ArrakisFrameGraphMutableResource* aRenderTarget) {
    //TODO
    return nullptr;
}

ArrakisFrameGraphResource* ArrakisFrameGraphBuilder::ReadInput(
  const std::vector<SharedPtr<ArrakisShaderTransformed>>& aShaders) {
    return mImpl->ReadInput(aShaders);
}

ArrakisFrameGraphMutableResource* ArrakisFrameGraphBuilder::UseRenderTarget(
  const std::vector<SharedPtr<ArrakisShaderTransformed>>& aShaders) {
    return mImpl->UseRenderTarget(aShaders);
}

SharedPtr<ArrakisFrameGraphBuilder::ModuleData> ArrakisFrameGraphBuilder::CreateResources(
  ArrakisDynamicRHI* aRhi, ArrakisRHIContext* aContext,
  const std::vector<SharedPtr<ArrakisShaderTransformed>>& aShaders) const {
    return mImpl->CreateResources(aRhi, aContext, aShaders);
}

void ArrakisFrameGraphBuilder::Build(const ArrakisFrameGraph& aFrameGraph) {
    mImpl->Build(aFrameGraph);
}

SharedPtr<ArrakisFrameGraphBuilder::ModuleData> ArrakisFrameGraphBuilder::Build(
  ArrakisDynamicRHI* aRhi, ArrakisRHIContext* aContext,
  const std::vector<SharedPtr<ArrakisShaderTransformed>>& aShaders) {
    return mImpl->Build(aRhi, aContext, aShaders);
}