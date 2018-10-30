#include "Renderer/Public/ModuleResource.h"

#include "RHI/Public/Buffer.h"
#include "RHI/Public/ShaderTransformed.h"

ModuleResources::ModuleResources(
  const std::vector<SharedPtr<ShaderTransformed>>& aShaders) {
    for (const auto& shader : aShaders) {
        auto vInputResource = shader->GetInput();
        while (vInputResource != nullptr) {
            if (Buffer* vBuffer = dynamic_cast<Buffer*>(vInputResource);
                vBuffer != nullptr) {
                mInputs.insert(vBuffer);
            }
            vInputResource = vInputResource->mNext;
        }

        auto vOutPutResource = shader->GetOutput();
        while (vOutPutResource != nullptr) {
            if (Buffer* vBuffer = dynamic_cast<Buffer*>(vOutPutResource);
                vBuffer != nullptr) {
                mOutputs.insert(vBuffer);
            }
            vOutPutResource = vOutPutResource->mNext;
        }

        auto vInoutResource = shader->GetOutput();
        while (vInoutResource != nullptr) {
            if (Buffer* vBuffer = dynamic_cast<Buffer*>(vInoutResource);
                vBuffer != nullptr) {
                mInouts.insert(vBuffer);
            }
            vInoutResource = vInoutResource->mNext;
        }
    }
}