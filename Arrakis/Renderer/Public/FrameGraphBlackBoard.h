#pragma once

#include <memory>
#include <typeindex>
#include <unordered_map>

#include "Common/Language.h"

class FrameGraphResource;
class FrameGraphMutableResource;

namespace FrameGraphBlackBoardTMP
{
struct FrameGraphData
{
    virtual FrameGraphResource* GetInput() {
        return nullptr;
    }  //TODO: implement it with pure virtual
    virtual FrameGraphMutableResource* GetOutput() { return nullptr; }

    virtual ~FrameGraphData() {}
};

template <typename TPassData>
struct FrameGraphBlackBoardData : FrameGraphData
{
    explicit FrameGraphBlackBoardData() : FrameGraphData(), mData() {}

    FrameGraphResource* GetInput() override { return mData.mInput; }

    FrameGraphMutableResource* GetOutput() override { return mData.mOutput; }

    TPassData mData;
};
};  // namespace FrameGraphBlackBoardTMP

class FrameGraphBlackBoard
{
  public:
    using tDataPair = std::pair<FrameGraphResource, FrameGraphMutableResource>;

    FrameGraphBlackBoard();

    template <class T>
    ARRAKIS_FORCEINLINE static T Add() {
        using namespace FrameGraphBlackBoardTMP;
        const auto vIt = mPassData.emplace(
          typeid(T), std::make_shared<FrameGraphData>(FrameGraphBlackBoardData<T>()));
        return T();
        //const auto vData = vIt->second;
        //return T{ vData->GetInput(), vData->GetOutput() };
    }

    template <class T>
    ARRAKIS_FORCEINLINE static T Get() {
        using namespace FrameGraphBlackBoardTMP;
        const auto vIt = mPassData.find(typeid(T));
        if (vIt == mPassData.end())
            return T();

        const auto vData = vIt->second;
        return T{vData->GetInput(), vData->GetOutput()};  //TODO design how to pass data
    }

  private:
    static std::unordered_map<
      std::type_index, std::shared_ptr<FrameGraphBlackBoardTMP::FrameGraphData>>
      mPassData;
};