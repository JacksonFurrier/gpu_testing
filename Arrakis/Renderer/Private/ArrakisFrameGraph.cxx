#include "Renderer/Public/ArrakisFrameGraph.h"

#include <cassert>
#include <memory>
#include <unordered_map>

#include "Renderer/Public/ArrakisFrameGraphBuilder.h"
#include "Renderer/Public/ArrakisFrameGraphExecutor.h"
#include "Renderer/Public/ArrakisModuleResource.h"

static std::unordered_map<std::string, std::shared_ptr<ArrakisFrameGraphTMP::ArrakisCallback> >
  gArrakisFramegraphCallbacks;

ArrakisFrameGraph::ArrakisFrameGraph() {
}

void ArrakisFrameGraph::AddRenderModuleCallbacks(
  std::string aCallbackName, std::shared_ptr<ArrakisFrameGraphTMP::ArrakisCallback> aCallbacks,
  const ArrakisModuleResources& aResources) {
    gArrakisFramegraphCallbacks.emplace(aCallbackName, aCallbacks);
    mArrakisCallbacks.push_back(aCallbackName);
    mResources.push_back(aResources);
}

void ArrakisFrameGraph::Build() {
    ArrakisFrameGraphBuilder vBuilder;
    for (uint32_t i = 0; i < mArrakisCallbacks.size(); ++i) {
        auto mCallback = gArrakisFramegraphCallbacks.find(mArrakisCallbacks[i])->second;
        mCallback->Build(vBuilder);
        const ArrakisModuleResources& vResources = mResources[i];
        for (uint32_t j = 0; j < i; ++j) {  //protoype
            const ArrakisModuleResources& vResources2 = mResources[j];
            bool dependent = false;
            for (const auto& itr : vResources.mInputs) {
                if (vResources2.mOutputs.find(itr) != vResources2.mOutputs.end()
                    || vResources2.mInouts.find(itr) != vResources2.mInouts.end()) {
                    dependent = true;
                }
            }
            for (const auto& itr : vResources.mOutputs) {
                assert(vResources2.mOutputs.find(itr) == vResources2.mOutputs.end());
                assert(vResources2.mInouts.find(itr) == vResources2.mInouts.end());
                assert(vResources2.mInouts.find(itr) == vResources2.mInouts.end());
            }
            for (const auto& itr : vResources.mInouts) {
                if (vResources2.mOutputs.find(itr) != vResources2.mOutputs.end()
                    || vResources2.mInouts.find(itr) != vResources2.mInouts.end()
                    || vResources2.mInputs.find(itr) != vResources2.mInputs.end()) {
                    dependent = true;
                }
            }
            if (dependent) {
                //TODO
            }
        }
    }
}

/*void ArrakisFrameGraph::Execute(const ArrakisRenderPassResource& aResources,
                                ArrakisRenderContext* aRenderContext) {
    ArrakisFrameGraphExecutor vExecutor;
    for (uint32_t i = 0; i < mArrakisCallbacks.size(); ++i) {
        auto mCallback = gArrakisFramegraphCallbacks.find(mArrakisCallbacks[i])->second;
        mCallback->Execute(aResources, aRenderContext);
    }
}*/