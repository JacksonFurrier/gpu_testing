#include "Renderer/Public/ArrakisFrameGraphBlackBoard.h"

#include <typeindex>
#include <unordered_map>

#include "RHI/Public/ArrakisFrameGraphMutableResource.h"
#include "RHI/Public/ArrakisFrameGraphResource.h"

ArrakisFrameGraphBlackBoard::ArrakisFrameGraphBlackBoard() {
}

//TODO:
std::unordered_map<std::type_index,
                   std::shared_ptr<ArrakisFrameGraphBlackBoardTMP::ArrakisFrameGraphData>>
  ArrakisFrameGraphBlackBoard::mPassData;