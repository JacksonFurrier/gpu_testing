#include "Renderer/Public/FrameGraphBuilder.h"

#include "RHI/Public/CommandBuffer.h"
#include "RHI/Public/DynamicRHI.h"
#include "RHI/Public/FrameGraphMutableResource.h"
#include "RHI/Public/RHIContext.h"
#include "RHI/Public/ShaderTransformed.h"
//#include "Renderer/Public/FrameGraph.h"

class FrameGraphBuilderImpl
{
  public:
    FrameGraphBuilderImpl() {}

    bool CheckCompatibility(const ShaderTransformed* aCurrShader,
                            const ShaderTransformed* aNextShader) const {
        if (aCurrShader->GetStage() == ShaderStage::COMPUTE
            || aNextShader->GetStage()
                 == ShaderStage::COMPUTE)  //support pure compute Queues
            return true;

        if (
          aCurrShader->GetStage()
          == aNextShader
               ->GetStage())  //we dont support multiple shaders in one stage yet, TODO: Primitive shaders opn VEGA
            return false;

        return true;  //TODO: check correct order of shaders
    }

    bool CheckShaderIO(const ShaderTransformed* aCurrShader,
                       const ShaderTransformed* aNextShader) const {
        //logic for matching inputs and outputs for shaders, Async computes complicates things
        //currently we assume that they are in correct order to ease traversal TODO: General order of inputs/outputs
        FrameGraphResource* vCurrShaderRes = aCurrShader->GetInput();
        while (vCurrShaderRes != nullptr) {
            FrameGraphResource* vNextShaderRes = aNextShader->GetInput();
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

    FrameGraphResource* ReadInput(
      const std::vector<SharedPtr<ShaderTransformed>>& aShaders) {
        using tShader = ShaderTransformed;
        FrameGraphResource* vInput =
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

    FrameGraphMutableResource* UseRenderTarget(
      const std::vector<SharedPtr<ShaderTransformed>>&
        aShaders)  //here emit WriteDescriptorSets, CreatePipelineLayouts!
    {
        return nullptr;
    }

    void Build(const FrameGraph& aFrameGraph) {}

    SharedPtr<FrameGraphBuilder::ModuleData> Build(
      DynamicRHI* aRhi, RHIContext* aContext,
      const std::vector<SharedPtr<ShaderTransformed>>& aShaders) {
        // RenderContext* vRenderContext = aContext->getRendererContext();
        //Queue is only used for building, it containes the command pool (might be changed later)
        return CreateResources(aRhi, aContext, aShaders);
    }

    SharedPtr<FrameGraphBuilder::ModuleData> CreateResources(
      DynamicRHI* aRhi, RHIContext* aContext,
      const std::vector<SharedPtr<ShaderTransformed>>&
        aShaders)  //allocate buffers, desc sets, layouts etc
    {
        uint32_t vTotalDescCount = 0;
        Pipeline::PipelineType vPipelineType = Pipeline::GRAPHICSPIPELINE;
        if (aShaders.size() == 1 && aShaders[0]->GetStage() == ShaderStage::COMPUTE)
            vPipelineType = Pipeline::COMPUTEPIPELINE;
        vTotalDescCount = aShaders.size();  //one set / shader
        /*for(const auto shader : aShaders)
        {
            vTotalDescCount += shader->mDescriptorCount;
        }*/
        auto vDescriptorPool =
          aRhi->RHICreateDescriptorPool(vTotalDescCount);  //ad type checking here!

        std::vector<UniquePtr<DescriptorSetLayout>>
          vDescSetLayouts;  //(vTotalDescCount); //support only one descset per shader?
        std::vector<DescriptorSet*> vDescSets;
        std::vector<UniquePtr<ShaderStageInfo>> vShaderStageInfos;

        // bool vHasGraphicsShader = false;  //set them later
        // bool vHasComputeShader = false;   //set them later

        auto vWrites = aRhi->RHICreateDescriptorWrite();

        for (const auto shader : aShaders)  //inout resources
        {
            //traverse all resources and map descriptor types
            std::vector<BufferType> vBufferTypes;
            auto* vInputResource = shader->GetInput();
            while (vInputResource != nullptr) {
                if (Buffer* vBuffer = dynamic_cast<Buffer*>(vInputResource);
                    vBuffer != nullptr) {
                    vBufferTypes.emplace_back(vBuffer->GetType());
                }
                vInputResource = vInputResource->mNext;
            }

            auto* vOutPutResource = shader->GetOutput();
            while (vOutPutResource != nullptr) {
                if (Buffer* vBuffer = dynamic_cast<Buffer*>(vOutPutResource);
                    vBuffer != nullptr) {
                    vBufferTypes.emplace_back(vBuffer->GetType());
                }
                vOutPutResource = vOutPutResource->mNext;
            }

            auto* vInoutResource = shader->GetInout();
            while (vInoutResource != nullptr) {
                if (Buffer* vBuffer = dynamic_cast<Buffer*>(vInoutResource);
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
                if (Buffer* vBuffer = dynamic_cast<Buffer*>(vInputResource);
                    vBuffer != nullptr) {
                    //aRhi->RHICreateBuffer(vBuffer->GetType(), vBuffer->mDescriptorIndex, vBuffer->mBindingIndex);
                    //it is auto allocated from shader
                    vWrites->Add(vDescriptorSet, vBuffer);
                }
                vInputResource = vInputResource->mNext;
            }

            vOutPutResource = shader->GetOutput();
            while (vOutPutResource != nullptr) {
                if (Buffer* vBuffer = dynamic_cast<Buffer*>(vOutPutResource);
                    vBuffer != nullptr) {
                    //aRhi->RHICreateBuffer(vBuffer->GetType(), vBuffer->mDescriptorIndex, vBuffer->mBindingIndex);
                    //it is auto allocated from shader
                    vWrites->Add(vDescriptorSet, vBuffer);
                }
                vOutPutResource = vOutPutResource->mNext;
            }

            vInoutResource = shader->GetInout();
            while (vInoutResource != nullptr) {
                if (Buffer* vBuffer = dynamic_cast<Buffer*>(vInoutResource);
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
        /*vCommandBuffer->StartRecording(CommandBuffer::RENDER_PASS_CONTINUE);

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
        SharedPtr<FrameGraphBuilder::ModuleData> vData =
          makeShared<FrameGraphBuilder::ModuleData>();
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
        vData->mResources = ModuleResources(aShaders);
        return vData;
    }
};

FrameGraphBuilder::FrameGraphBuilder()
  : mImpl(std::make_shared<FrameGraphBuilderImpl>()) {
}

FrameGraphResource* FrameGraphBuilder::ReadInput(FrameGraphResource* aInput) {
    //TODO
    return nullptr;
}

FrameGraphMutableResource* FrameGraphBuilder::UseRenderTarget(
  FrameGraphMutableResource* aRenderTarget) {
    //TODO
    return nullptr;
}

FrameGraphResource* FrameGraphBuilder::ReadInput(
  const std::vector<SharedPtr<ShaderTransformed>>& aShaders) {
    return mImpl->ReadInput(aShaders);
}

FrameGraphMutableResource* FrameGraphBuilder::UseRenderTarget(
  const std::vector<SharedPtr<ShaderTransformed>>& aShaders) {
    return mImpl->UseRenderTarget(aShaders);
}

SharedPtr<FrameGraphBuilder::ModuleData> FrameGraphBuilder::CreateResources(
  DynamicRHI* aRhi, RHIContext* aContext,
  const std::vector<SharedPtr<ShaderTransformed>>& aShaders) const {
    return mImpl->CreateResources(aRhi, aContext, aShaders);
}

void FrameGraphBuilder::Build(const FrameGraph& aFrameGraph) {
    mImpl->Build(aFrameGraph);
}

SharedPtr<FrameGraphBuilder::ModuleData> FrameGraphBuilder::Build(
  DynamicRHI* aRhi, RHIContext* aContext,
  const std::vector<SharedPtr<ShaderTransformed>>& aShaders) {
    return mImpl->Build(aRhi, aContext, aShaders);
}