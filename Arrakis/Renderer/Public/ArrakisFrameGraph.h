#pragma once

#include <functional>
#include <memory>
#include <string>
#include <type_traits>
#include <vector>

#include "Renderer/Public/ArrakisFrameGraphBlackBoard.h"

#include "Common/Language.h"

class ArrakisFrameGraphBuilder;
class ArrakisFrameGraphBlackBoard;
class ArrakisRenderContext;
class ArrakisRenderPassResource;
class ArrakisModuleResources;
class ArrakisCommandQueue;
class ArrakisRHIContext;
class ArrakisMeshManager;
class TmpSharedData;

struct ArrakisFrameGraphBuildData
{
    ArrakisRHIContext* mContext;
    ArrakisMeshManager* mMeshManager;
};

struct ArrakisFrameGraphExecuteData
{
    //const ArrakisRenderPassResource& aResources;
    ArrakisRHIContext* mContext;
    ArrakisMeshManager* mMeshManager;
    TmpSharedData* mSharedData;
};

namespace ArrakisFrameGraphTMP
{
struct ArrakisCallback
{
    virtual ~ArrakisCallback() {}

    virtual void Build(ArrakisFrameGraphBuildData& aData) = 0;
    virtual void Execute(ArrakisFrameGraphExecuteData& aData) = 0;
};

template <typename LambdaSetup, typename LambdaExecute>
struct ArrakisFrameGraphCallback final
  : LambdaSetup
  , LambdaExecute
  , ArrakisCallback
{
    ArrakisFrameGraphCallback(LambdaSetup aSetupLambda, LambdaExecute aExecuteLambda)
      : LambdaSetup(std::move(aSetupLambda)), LambdaExecute(std::move(aExecuteLambda)) {}

    using LambdaSetup::operator();
    using LambdaExecute::operator();

    void Build(ArrakisFrameGraphBuildData& aData) override { (*this)(aData); }
    void Execute(ArrakisFrameGraphExecuteData& aData) override { (*this)(aData); }
};

template <typename LambdaSetup, typename LambdaExecute>
auto ArrakisCombineCallback(LambdaSetup&& aSetupLambda, LambdaExecute&& aExecuteLambda) {
    return std::make_shared<
      ArrakisFrameGraphCallback<std::decay_t<LambdaSetup>, std::decay_t<LambdaExecute>>>(
      std::forward<LambdaSetup>(aSetupLambda), std::forward<LambdaExecute>(aExecuteLambda));
}
}  // namespace ArrakisFrameGraphTMP

class ArrakisFrameGraph
{
  public:
    using ArrakisModuleHandle = std::string;
    ArrakisFrameGraph();

    template <class T, typename L1, typename L2>
    ARRAKIS_FORCEINLINE const T AddCallBackPass(std::string aCallbackName, L1 aSetupLambda,
                                                L2 aExecuteLambda,
                                                const ArrakisModuleResources& aResouces) {
        const T& vInstance = ArrakisFrameGraphBlackBoard::Get<T>();

        if (vInstance.mInput == nullptr || vInstance.mOutput == nullptr) {
            const T& vInstance = ArrakisFrameGraphBlackBoard::Add<T>();
            AddRenderModuleCallbacks(
              aCallbackName,
              ArrakisFrameGraphTMP::ArrakisCombineCallback(aSetupLambda, aExecuteLambda),
              aResouces);
            return vInstance;
        }
        else {
            return vInstance;
        }
    }

    void Build(ArrakisFrameGraphBuildData& aData);
    void Execute(ArrakisFrameGraphExecuteData& aData);

    //it should have these types here
    //std::vector<> mResourceHandles;
    //std::vector<> mRenderPasses;
    //std::vector<> mResources; //Resources in registry
  private:
    std::vector<ArrakisModuleHandle> mArrakisCallbacks;  //Stored in registration order
    std::vector<ArrakisModuleResources> mResources;
    //TODO: is it a good idea to unite the two callbacks?
    void AddRenderModuleCallbacks(std::string aCallbackName,
                                  std::shared_ptr<ArrakisFrameGraphTMP::ArrakisCallback> aCallbacks,
                                  const ArrakisModuleResources& aResources);
};
