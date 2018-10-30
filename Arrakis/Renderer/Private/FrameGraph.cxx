#include "Renderer/Public/FrameGraph.h"

#include <cassert>
#include <memory>
#include <unordered_map>
//#include <vector>

#include "Renderer/Public/FrameGraphBuilder.h"
#include "Renderer/Public/FrameGraphExecutor.h"
#include "Renderer/Public/ModuleResource.h"

static std::unordered_map<std::string, std::shared_ptr<FrameGraphTMP::Callback> >
  gFramegraphCallbacks;

//static std::vector

FrameGraph::FrameGraph() {
}

void FrameGraph::AddRenderModuleCallbacks(
  std::string aCallbackName, std::shared_ptr<FrameGraphTMP::Callback> aCallbacks,
  const ModuleResources& aResources) {
    gFramegraphCallbacks.emplace(aCallbackName, aCallbacks);
    mCallbacks.push_back(aCallbackName);
    mResources.push_back(aResources);
}

void FrameGraph::Build(FrameGraphBuildData& aData) {
    for (uint32_t i = 0; i < mCallbacks.size(); ++i) {
        auto mCallback = gFramegraphCallbacks.find(mCallbacks[i])->second;
        mCallback->Build(aData);
        const ModuleResources& vResources = mResources[i];
        for (uint32_t j = 0; j < i; ++j) {  //protoype
            const ModuleResources& vResources2 = mResources[j];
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

void FrameGraph::Execute(FrameGraphExecuteData& aData) {
    for (uint32_t i = 0; i < mCallbacks.size(); ++i) {
        auto mCallback = gFramegraphCallbacks.find(mCallbacks[i])->second;
        mCallback->Execute(aData);
    }
}