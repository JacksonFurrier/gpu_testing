#pragma once

#include <memory>
#include <typeindex>
#include <unordered_map>

#include "Common/Language.h"

class ArrakisFrameGraphResource;
class ArrakisFrameGraphMutableResource;

namespace ArrakisFrameGraphBlackBoardTMP
{
struct ArrakisFrameGraphData
{
    virtual ArrakisFrameGraphResource* GetInput() {
        return nullptr;
    }  //TODO: implement it with pure virtual
    virtual ArrakisFrameGraphMutableResource* GetOutput() { return nullptr; }

    virtual ~ArrakisFrameGraphData() {}
};

template <typename TPassData>
struct ArrakisFrameGraphBlackBoardData : ArrakisFrameGraphData
{
    explicit ArrakisFrameGraphBlackBoardData() : ArrakisFrameGraphData(), mData() {}

    ArrakisFrameGraphResource* GetInput() override { return mData.mInput; }

    ArrakisFrameGraphMutableResource* GetOutput() override { return mData.mOutput; }

    TPassData mData;
};
};  // namespace ArrakisFrameGraphBlackBoardTMP

class ArrakisFrameGraphBlackBoard
{
  public:
    using tDataPair = std::pair<ArrakisFrameGraphResource, ArrakisFrameGraphMutableResource>;

    ArrakisFrameGraphBlackBoard();

    template <class T>
    ARRAKIS_FORCEINLINE static T Add() {
        using namespace ArrakisFrameGraphBlackBoardTMP;
        const auto vIt = mPassData.emplace(
          typeid(T), std::make_shared<ArrakisFrameGraphData>(ArrakisFrameGraphBlackBoardData<T>()));
        return T();
        //const auto vData = vIt->second;
        //return T{ vData->GetInput(), vData->GetOutput() };
    }

    template <class T>
    ARRAKIS_FORCEINLINE static T Get() {
        using namespace ArrakisFrameGraphBlackBoardTMP;
        const auto vIt = mPassData.find(typeid(T));
        if (vIt == mPassData.end())
            return T();

        const auto vData = vIt->second;
        return T{vData->GetInput(), vData->GetOutput()};  //TODO design how to pass data
    }

  private:
    static std::unordered_map<
      std::type_index, std::shared_ptr<ArrakisFrameGraphBlackBoardTMP::ArrakisFrameGraphData>>
      mPassData;
};