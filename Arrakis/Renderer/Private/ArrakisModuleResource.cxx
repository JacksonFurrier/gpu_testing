#include "Renderer/Public/ArrakisModuleResource.h"

#include "RHI/Public/ArrakisBuffer.h"
#include "RHI/Public/ArrakisShaderTransformed.h"

ArrakisModuleResources::ArrakisModuleResources(
  const std::vector<SharedPtr<ArrakisShaderTransformed>>& aShaders) {
    for (const auto& shader : aShaders) {
        auto vInputResource = shader->GetInput();
        while (vInputResource != nullptr) {
            if (ArrakisBuffer* vBuffer = dynamic_cast<ArrakisBuffer*>(vInputResource);
                vBuffer != nullptr) {
                mInputs.insert(vBuffer);
            }
            vInputResource = vInputResource->mNext;
        }

        auto vOutPutResource = shader->GetOutput();
        while (vOutPutResource != nullptr) {
            if (ArrakisBuffer* vBuffer = dynamic_cast<ArrakisBuffer*>(vOutPutResource);
                vBuffer != nullptr) {
                mOutputs.insert(vBuffer);
            }
            vOutPutResource = vOutPutResource->mNext;
        }

        auto vInoutResource = shader->GetOutput();
        while (vInoutResource != nullptr) {
            if (ArrakisBuffer* vBuffer = dynamic_cast<ArrakisBuffer*>(vInoutResource);
                vBuffer != nullptr) {
                mInouts.insert(vBuffer);
            }
            vInoutResource = vInoutResource->mNext;
        }
    }
}