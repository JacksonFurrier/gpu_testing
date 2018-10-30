#include "Renderer/Public/FrameGraphBlackBoard.h"

#include <typeindex>
#include <unordered_map>

#include "RHI/Public/FrameGraphMutableResource.h"
#include "RHI/Public/FrameGraphResource.h"

FrameGraphBlackBoard::FrameGraphBlackBoard() {
}

//TODO:
std::unordered_map<std::type_index,
                   std::shared_ptr<FrameGraphBlackBoardTMP::FrameGraphData>>
  FrameGraphBlackBoard::mPassData;