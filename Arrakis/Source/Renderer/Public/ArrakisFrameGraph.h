#pragma once

#include "ArrakisFrameGraphBlackBoard.h"
#include <functional>
#include <type_traits>
#include <vector>

class ArrakisFrameGraphBuilder;
class ArrakisFrameGraphBlackBoard;
class ArrakisRenderContext;
class ArrakisRenderPassResource;

namespace ArrakisFrameGraphTMP
{    
    struct ArrakisCallback
    {        
        virtual ~ArrakisCallback(){}
    };

    template<typename LambdaSetup, typename LambdaExecute>
    struct ArrakisFrameGraphCallback : LambdaSetup, LambdaExecute, ArrakisCallback
    {
        ArrakisFrameGraphCallback(LambdaSetup aSetupLambda, LambdaExecute aExecuteLambda)
        : LambdaSetup(std::move(aSetupLambda)), LambdaExecute(std::move(aExecuteLambda))
        {}

        using LambdaSetup::operator();
        using LambdaExecute::operator();
    };

    template<typename LambdaSetup, typename LambdaExecute>
    auto ArrakisCombineCallback(LambdaSetup &&aSetupLambda, LambdaExecute&& aExecuteLambda)
    {
        return ArrakisFrameGraphCallback< std::decay_t<LambdaSetup>, std::decay_t<LambdaExecute> >
        (
         std::forward<LambdaSetup>(aSetupLambda),
         std::forward<LambdaExecute>(aExecuteLambda)
        );
    }
}

class ArrakisFrameGraph
{
public:
    using ArrakisModuleHandle = std::string;
    ArrakisFrameGraph();

    template<class T, typename L1, typename L2>
    __forceinline const T AddCallBackPass(std::string aCallbackName, L1 aSetupLambda, L2 aExecuteLambda)
    {
        const T& vInstance = ArrakisFrameGraphBlackBoard::Get<T>();

        if(vInstance.mInput == nullptr || vInstance.mOutput == nullptr)
        {
            const T& vInstance = ArrakisFrameGraphBlackBoard::Add<T>();
            AddRenderModuleCallbacks(aCallbackName, ArrakisFrameGraphTMP::ArrakisCombineCallback(aSetupLambda, aExecuteLambda));
            return vInstance;
        }
        else{
            return vInstance;
        }
    }

    void Build();


    //it should have these types here
    //std::vector<> mResourceHandles;
    //std::vector<> mRenderPasses;
    //std::vector<> mResources; //Resources in registry
private:
    std::vector<ArrakisModuleHandle> mArrakisCallbacks;  //Stored in registration order
    //TODO: is it a good idea to unite the two callbacks? 
    void AddRenderModuleCallbacks(std::string aCallbackName, ArrakisFrameGraphTMP::ArrakisCallback&& aCallbacks);
};
