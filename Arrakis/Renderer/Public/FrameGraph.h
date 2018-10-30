#pragma once

#include <functional>
#include <memory>
#include <string>
#include <type_traits>
#include <vector>

#include "Renderer/Public/FrameGraphBlackBoard.h"

#include "Common/Language.h"

class FrameGraphBuilder;
class FrameGraphBlackBoard;
class RenderContext;
class RenderPassResource;
class ModuleResources;
class CommandQueue;
class RHIContext;
class MeshManager;
class TmpSharedData;

struct FrameGraphBuildData
{
    RHIContext* mContext;
    MeshManager* mMeshManager;
};

struct FrameGraphExecuteData
{
    //const RenderPassResource& aResources;
    RHIContext* mContext;
    MeshManager* mMeshManager;
    TmpSharedData* mSharedData;
};

namespace FrameGraphTMP
{
struct Callback
{
    virtual ~Callback() {}

    virtual void Build(FrameGraphBuildData& aData) = 0;
    virtual void Execute(FrameGraphExecuteData& aData) = 0;
};

template <typename LambdaSetup, typename LambdaExecute>
struct FrameGraphCallback final
  : LambdaSetup
  , LambdaExecute
  , Callback
{
    FrameGraphCallback(LambdaSetup aSetupLambda, LambdaExecute aExecuteLambda)
      : LambdaSetup(std::move(aSetupLambda)), LambdaExecute(std::move(aExecuteLambda)) {}

    using LambdaSetup::operator();
    using LambdaExecute::operator();

    void Build(FrameGraphBuildData& aData) override { (*this)(aData); }
    void Execute(FrameGraphExecuteData& aData) override { (*this)(aData); }
};

template <typename LambdaSetup, typename LambdaExecute>
auto CombineCallback(LambdaSetup&& aSetupLambda, LambdaExecute&& aExecuteLambda) {
    return std::make_shared<
      FrameGraphCallback<std::decay_t<LambdaSetup>, std::decay_t<LambdaExecute>>>(
      std::forward<LambdaSetup>(aSetupLambda), std::forward<LambdaExecute>(aExecuteLambda));
}
}  // namespace FrameGraphTMP

class FrameGraph
{
  public:
    using ModuleHandle = std::string;
    FrameGraph();

    template <class T, typename L1, typename L2>
    ARRAKIS_FORCEINLINE const T AddCallBackPass(std::string aCallbackName, L1 aSetupLambda,
                                                L2 aExecuteLambda,
                                                const ModuleResources& aResouces) {
        const T& vInstance = FrameGraphBlackBoard::Get<T>();

        if (vInstance.mInput == nullptr || vInstance.mOutput == nullptr) {
            const T& vInstance = FrameGraphBlackBoard::Add<T>();
            AddRenderModuleCallbacks(
              aCallbackName,
              FrameGraphTMP::CombineCallback(aSetupLambda, aExecuteLambda),
              aResouces);
            return vInstance;
        }
        else {
            return vInstance;
        }
    }

    void Build(FrameGraphBuildData& aData);
    void Execute(FrameGraphExecuteData& aData);

    //it should have these types here
    //std::vector<> mResourceHandles;
    //std::vector<> mRenderPasses;
    //std::vector<> mResources; //Resources in registry
  private:
    std::vector<ModuleHandle> mCallbacks;  //Stored in registration order
    std::vector<ModuleResources> mResources;
    //TODO: is it a good idea to unite the two callbacks?
    void AddRenderModuleCallbacks(std::string aCallbackName,
                                  std::shared_ptr<FrameGraphTMP::Callback> aCallbacks,
                                  const ModuleResources& aResources);
};
