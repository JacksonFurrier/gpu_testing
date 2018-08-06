#pragma once

#include <unordered_map>
#include <typeindex>
#include <memory>

class ArrakisFrameGraphResource;
class ArrakisFrameGraphMutableResource;

namespace ArrakisFrameGraphBlackBoardTMP
{  
    struct ArrakisFrameGraphData
    {        
        virtual ArrakisFrameGraphResource* GetInput() { return nullptr; } //TODO: implement it with pure virtual
        virtual ArrakisFrameGraphMutableResource* GetOutput() { return nullptr; }

        virtual ~ArrakisFrameGraphData(){}
    };

    template<typename TPassData>
    struct ArrakisFrameGraphBlackBoardData : ArrakisFrameGraphData
    {
        explicit ArrakisFrameGraphBlackBoardData()
        : ArrakisFrameGraphData(), mData()
        {
        }

        ArrakisFrameGraphResource* GetInput() override
        {
            return mData.mInput;
        }

        ArrakisFrameGraphMutableResource* GetOutput() override
        {
            return mData.mOutput;
        }

        TPassData mData;
    };
};

class ArrakisFrameGraphBlackBoard
{
public:
    using tDataPair = std::pair<ArrakisFrameGraphResource, ArrakisFrameGraphMutableResource>;

    ArrakisFrameGraphBlackBoard();

    template<class T>
    __forceinline static T Add()
    {     
        using namespace ArrakisFrameGraphBlackBoardTMP;
        const auto vIt = mPassData.emplace(typeid(T),
                                           std::make_shared<ArrakisFrameGraphData>(ArrakisFrameGraphBlackBoardData<T>()));
        return T();
        //const auto vData = vIt->second;
        //return T{ vData->GetInput(), vData->GetOutput() };
    }

    template<class T>
    __forceinline static T Get()
    {
        using namespace ArrakisFrameGraphBlackBoardTMP;
        const auto vIt = mPassData.find(typeid(T));
        if (vIt == mPassData.end())
            return T();

        const auto vData = vIt->second;
        return T{ vData->GetInput(), vData->GetOutput() }; //TODO design how to pass data
    }

private:
    static std::unordered_map<std::type_index,
                              std::shared_ptr<ArrakisFrameGraphBlackBoardTMP::ArrakisFrameGraphData>> mPassData;

};